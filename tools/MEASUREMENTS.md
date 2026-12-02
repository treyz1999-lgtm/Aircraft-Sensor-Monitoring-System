# Aircraft Sensor Monitor evidence tools

From the repository root on Windows with GCC available as `g++`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/run-measurements.ps1
```

This compiles the existing sensor, monitor and event-log implementation with `-std=c++20 -O2 -Wall -Wextra -pedantic`, then runs the standalone harness. No application source is modified. The report includes revision/dirty state, compiler/OS information, source SHA256 hashes, checks and raw batch timing samples. The runner also probes whether the terminal input file compiles on the host; a failed platform probe is recorded separately from core test failures.

On macOS/Linux the core harness can also be compiled directly:

```sh
mkdir -p measurement-results
c++ -std=c++20 -O2 -Wall -Wextra -pedantic -I include tools/measurements.cpp src/sensor.cpp src/sensor_monitor.cpp src/event_log.cpp src/temperature_sensor.cpp src/voltage_sensor.cpp src/pressure_sensor.cpp src/altitude_sensor.cpp src/fuel_sensor.cpp -o measurement-results/measurements
./measurement-results/measurements > measurement-results/core.json
```

The direct executable outputs core JSON and returns nonzero when a check fails. Unlike the PowerShell wrapper, it does not add environment metadata; record compiler/version, flags, revision and OS when sharing those results.

## Checks and timing definitions

The 72 boundary cases exercise the concrete five sensor configurations at each configured limit minus 0.01, equal to the limit and plus 0.01. Expected severity is explicitly specified in the harness; inclusive equality and most-severe precedence are checked. These are simulation thresholds, not aircraft specifications. Additional checks cover missing one-sided limits, initial readings, per-sensor initial events, repeated same-severity values, escalation, monitor-level recovery, event fields and timestamp capture, and independent sensor histories. Checks count assertions rather than all being distinct end-to-end scenarios.

One controlled ten-reading sequence emits six events; unchanged readings/statuses are suppressed. Its expected counts and actual counts are retained. Post-failure recovery is a monitor check; the full application terminates on failure.

Two bounded workloads each use one warmup batch and 30 measured batches of 10,000 evaluations. Unchanged-state evaluation retains only the initial log entry. Alternating failure/recovery includes reading updates, timestamp capture, event/vector allocations and logging. Timing uses `steady_clock`, excludes construction and initial evaluation, and divides each batch duration by 10,000. Reported median/p95 describe **batch-average cost per evaluation**, not individual latency percentiles, end-to-end sensor detection, UI throughput or a real-time guarantee. Raw batch averages are saved. No before/after improvement is implied.

The Windows host can compile these core files. The interactive app uses POSIX `termios.h`; Windows GCC cannot compile that input handler unchanged. Full interactive Q/q exit, terminal restoration, non-TTY behavior and complete-cycle failure shutdown remain separate Mac/Linux checks. Historical candidate confirmation of terminal restoration remains valid as historical manual evidence; this harness does not replace it with a fresh terminal test.
