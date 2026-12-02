#include "sensor_monitor.h"
#include "temperature_sensor.h"
#include "voltage_sensor.h"
#include "pressure_sensor.h"
#include "altitude_sensor.h"
#include "fuel_sensor.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using S = SensorStatus;
const char* label(S s) {
    switch(s) { case S::OK:return "OK";case S::WARNING:return "WARNING";
        case S::CRITICAL:return "CRITICAL";case S::FAILED:return "FAILED"; }
    return "UNKNOWN";
}
struct Check { std::string name; bool passed; std::string expected; std::string actual; };
std::vector<Check> checks;
void check(std::string name,bool passed,std::string expected="",std::string actual=""){checks.push_back({name,passed,expected,actual});}
void set(Sensor& s,double value){s.updateReading(value-s.getReading());}
struct Bound { double value; bool lower; S severity; S inside; };
void boundaries(Sensor& sensor,const std::vector<Bound>& bounds){
    for(const auto& b:bounds) for(int delta : {-1,0,1}) {
        const double value=b.value+delta*.01;
        const S expected=(b.lower?delta<=0:delta>=0)?b.severity:b.inside;
        set(sensor,value); SensorMonitor monitor;
        const auto result=monitor.evaluateSensor(sensor);
        check(sensor.getName()+" boundary "+std::to_string(b.value)+" offset "+std::to_string(delta),result.status==expected,label(expected),label(result.status));
    }
}
class Controlled : public Sensor {
public:
    Controlled(std::string n="Controlled"):Sensor(n,"test",50){
        minWarningThreshold=30;maxWarningThreshold=70;
        minCriticalThreshold=20;maxCriticalThreshold=80;
        minFailureThreshold=10;maxFailureThreshold=90;
    }
    void generateReading() override {}
};
int main(){
    TemperatureSensor temp; VoltageSensor volt; PressureSensor pressure; AltitudeSensor altitude; FuelSensor fuel;
    boundaries(temp,{{60,true,S::WARNING,S::OK},{110,false,S::WARNING,S::OK},{40,true,S::CRITICAL,S::WARNING},{125,false,S::CRITICAL,S::WARNING},{20,true,S::FAILED,S::CRITICAL},{140,false,S::FAILED,S::CRITICAL}});
    boundaries(volt,{{24,true,S::WARNING,S::OK},{30,false,S::WARNING,S::OK},{22,true,S::CRITICAL,S::WARNING},{32,false,S::CRITICAL,S::WARNING},{20,true,S::FAILED,S::CRITICAL},{34,false,S::FAILED,S::CRITICAL}});
    boundaries(pressure,{{2600,true,S::WARNING,S::OK},{3400,false,S::WARNING,S::OK},{2300,true,S::CRITICAL,S::WARNING},{3700,false,S::CRITICAL,S::WARNING},{2000,true,S::FAILED,S::CRITICAL},{4000,false,S::FAILED,S::CRITICAL}});
    boundaries(altitude,{{25000,false,S::WARNING,S::OK},{35000,false,S::CRITICAL,S::WARNING},{45000,false,S::FAILED,S::CRITICAL}});
    boundaries(fuel,{{30,true,S::WARNING,S::OK},{15,true,S::CRITICAL,S::WARNING},{5,true,S::FAILED,S::CRITICAL}});
    set(altitude,-100);set(fuel,200); SensorMonitor oneSided;
    check("altitude has no lower limit",oneSided.evaluateSensor(altitude).status==S::OK);
    check("fuel has no upper limit",oneSided.evaluateSensor(fuel).status==S::OK);
    std::vector<std::unique_ptr<Sensor>> initial;
    initial.emplace_back(std::make_unique<TemperatureSensor>());initial.emplace_back(std::make_unique<VoltageSensor>());
    initial.emplace_back(std::make_unique<PressureSensor>());initial.emplace_back(std::make_unique<AltitudeSensor>());initial.emplace_back(std::make_unique<FuelSensor>());
    SensorMonitor first;
    for(const auto& p:initial) check(p->getName()+" configured start OK",first.evaluateSensor(*p).status==S::OK);
    check("five initial sensor events",first.getEventLog().getEvents().size()==5);
    Controlled s; SensorMonitor transitions;
    const std::vector<double> readings{50,50,51,70,71,80,90,89,69,69};
    const std::vector<S> expected{S::OK,S::OK,S::OK,S::WARNING,S::WARNING,S::CRITICAL,S::FAILED,S::CRITICAL,S::OK,S::OK};
    const std::vector<int> counts{1,1,1,2,2,3,4,5,6,6};
    for(size_t i=0;i<readings.size();++i){
        set(s,readings[i]);const auto before=std::chrono::system_clock::now();const auto result=transitions.evaluateSensor(s);const auto after=std::chrono::system_clock::now();
        check("transition state "+std::to_string(i),result.status==expected[i],label(expected[i]),label(result.status));
        const auto& events=transitions.getEventLog().getEvents();
        check("transition event count "+std::to_string(i),events.size()==static_cast<size_t>(counts[i]),std::to_string(counts[i]),std::to_string(events.size()));
        if(i==0||counts[i]!=counts[i-1]){const auto& event=events.back();check("event fields and timestamp "+std::to_string(i),event.state.reading==readings[i]&&event.state.status==expected[i]&&event.state.sensorName==s.getName()&&event.state.unit==s.getUnit()&&event.timestamp>=before&&event.timestamp<=after);}
    }
    Controlled other("Other");transitions.evaluateSensor(other);check("separate sensor initial event",transitions.getEventLog().getEvents().size()==7);
    // Benchmark unchanged-state evaluation separately from transition/log allocation.
    std::vector<std::vector<double>> timings;
    for(bool changing:{false,true}){
        std::vector<double> samples;
        for(int sample=-1;sample<30;++sample){
            Controlled measured;SensorMonitor monitor;monitor.evaluateSensor(measured);
            constexpr int count=10000;size_t checksum=0;
            const auto start=std::chrono::steady_clock::now();
            for(int i=0;i<count;++i){if(changing)set(measured,i%2?50:90);checksum+=static_cast<int>(monitor.evaluateSensor(measured).status);}
            const double ns=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-start).count()/count;
            if(sample>=0)samples.push_back(ns);
            if(checksum==static_cast<size_t>(-1))return 2;
            if(sample==0)check(changing?"benchmark transition event total":"benchmark unchanged event total",monitor.getEventLog().getEvents().size()==(changing?10001:1));
        }timings.push_back(samples);
    }
    std::cout<<"{\"checks\":[";bool comma=false;int failed=0;
    for(const auto& c:checks){if(comma)std::cout<<',';comma=true;std::cout<<"{\"name\":\""<<c.name<<"\",\"passed\":"<<(c.passed?"true":"false")<<",\"expected\":\""<<c.expected<<"\",\"actual\":\""<<c.actual<<"\"}";if(!c.passed)++failed;}
    std::cout<<"],\"timingUnit\":\"nanoseconds per evaluation, averaged within 10000-evaluation batch\",\"timings\":[";
    for(size_t i=0;i<timings.size();++i){if(i)std::cout<<',';const auto& raw=timings[i];auto sorted=raw;std::sort(sorted.begin(),sorted.end());std::cout<<"{\"workload\":\""<<(i?"alternating failure/recovery with event allocation":"unchanged state, logging suppressed")<<"\",\"batchSize\":10000,\"warmupBatches\":1,\"measuredBatches\":30,\"medianBatchAverageNs\":"<<(sorted[14]+sorted[15])/2<<",\"p95BatchAverageNs\":"<<sorted[28]<<",\"rawBatchAverageNs\":[";for(size_t j=0;j<raw.size();++j){if(j)std::cout<<',';std::cout<<raw[j];}std::cout<<"]}";}
    std::cout<<"],\"boundaryCases\":72,\"transitionSequenceReadings\":10,\"transitionSequenceEvents\":6,\"passed\":"<<checks.size()-failed<<",\"failed\":"<<failed<<"}\n";
    return failed?1:0;
}
