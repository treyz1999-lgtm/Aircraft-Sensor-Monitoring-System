param([string]$Output = 'measurement-results/baseline-01.json')
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
Push-Location $repo
try {
    $target = [IO.Path]::GetFullPath((Join-Path $repo $Output))
    $resultDir = Split-Path $target -Parent
    New-Item -ItemType Directory -Force -Path $resultDir | Out-Null
    $compiler = (Get-Command g++ -ErrorAction Stop).Source
    $sources = @('tools/measurements.cpp', 'src/sensor.cpp', 'src/sensor_monitor.cpp', 'src/event_log.cpp',
        'src/temperature_sensor.cpp', 'src/voltage_sensor.cpp', 'src/pressure_sensor.cpp', 'src/altitude_sensor.cpp', 'src/fuel_sensor.cpp')
    $binary = Join-Path $resultDir 'measurements.exe'
    & $compiler -std=c++20 -O2 -Wall -Wextra -pedantic -I include @sources -o $binary
    if ($LASTEXITCODE -ne 0) { throw 'Measurement compilation failed.' }
    $raw = & $binary
    $testExit = $LASTEXITCODE
    $measurement = $raw | ConvertFrom-Json
    $hashes = [ordered]@{}
    foreach ($file in @($sources) + @(Get-ChildItem include -Filter '*.h' | ForEach-Object { 'include/' + $_.Name }) + @('tools/run-measurements.ps1')) {
        $hashes[$file] = (Get-FileHash -Algorithm SHA256 -LiteralPath $file).Hash
    }
    # Probe platform compatibility without changing the POSIX input implementation.
    $ErrorActionPreference = 'Continue'
    try {
        $probe = & $compiler -std=c++20 -I include -fsyntax-only src/input_handler.cpp 2>&1 | Out-String
        $probeExit = $LASTEXITCODE
    } finally { $ErrorActionPreference = 'Stop' }
    $report = [ordered]@{
        schemaVersion = 1
        utc = [DateTime]::UtcNow.ToString('o')
        environment = [ordered]@{
            commit = (& git rev-parse HEAD | Out-String).Trim()
            dirty = [bool](& git status --porcelain | Out-String).Trim()
            os = [Environment]::OSVersion.VersionString
            processors = [Environment]::ProcessorCount
            compilerPath = $compiler
            compilerVersion = (& $compiler --version | Out-String).Trim()
            compilerFlags = '-std=c++20 -O2 -Wall -Wextra -pedantic; no LTO'
            sourceSha256 = $hashes
        }
        measurements = $measurement
        terminalInputCompileProbe = @{exitCode=$probeExit;diagnostics=$probe.Trim();scope='input_handler.cpp syntax only under this Windows compiler'}
        limitations = @(
            'Simulation parameters, not real aircraft data or aviation safety validation.',
            'Core sensor/monitor/event-log execution only; full app, UI, terminal restoration and full-cycle shutdown were not executed.',
            'Timing percentiles describe averages of 10000-evaluation batches, not individual evaluation latencies.',
            'Thirty measured batches per workload after one warmup; one controlled sensor per batch; not five-sensor UI throughput.',
            'Alternating workload includes reading updates, event allocation and timestamps; unchanged workload suppresses logs.',
            'Single local run, no before/after speedup, production capacity or real-time deadline guarantee.',
            'Recovery after FAILED is tested at monitor level; the full app stops at FAILED.'
        )
    }
    $report | ConvertTo-Json -Depth 20 | Set-Content -Encoding UTF8 -LiteralPath $target
    Write-Output "Saved $target; $($measurement.passed) passed, $($measurement.failed) failed."
    if ($testExit -ne 0) { throw 'One or more core checks failed; inspect saved evidence.' }
} finally { Pop-Location }
