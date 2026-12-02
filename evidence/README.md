# Aircraft Sensor Monitor — collected evidence

December 2, 2026. Core collection completed on Windows using GCC 16.1.0 / MSYS2 MinGW, C++20, `-O2`, no LTO. App sources unchanged; collection preceded committing/pushing the new harness/runner on `feature/measurement-tools`. Raw report: `baseline-01.json`; method: `../tools/MEASUREMENTS.md`.

## Verified findings

- **109/109 assertions passed**, including **72 threshold-boundary cases** across all five configured sensor types and all 24 configured limits.
- Exact limit equality receives the applicable severity; failure takes precedence over critical and warning. One-sided altitude/fuel limits behave as configured.
- Five configured starting readings classify OK and produce five initial events.
- A deterministic ten-reading escalation/recovery sequence produces **six events**, suppressing repeated same-status readings. Individual state/count checks and emitted event reading/status/name/unit/timestamp checks passed. Separate sensor names have separate first-event histories.
- Monitor-level recovery after FAILED was exercised; the full app still stops at FAILED.

| Core workload | Median batch-average ns/evaluation | p95 batch-average ns/evaluation |
| --- | --- | --- |
| Unchanged state, logging suppressed | 26.91 | 28.75 |
| Alternating failure/recovery, event allocation included | 94.01 | 112.53 |

Thirty measured 10,000-evaluation batches per workload after one warmup batch. These are batch-average costs in a single local core run, **not individual latency percentiles**, sensor throughput, end-to-end response times, production capacity or measured optimization gains. The state-transition/logging evidence is more useful resume material than presenting these tiny timings without context.

## Remaining optional/platform evidence

- Full interactive build/run on Mac/Linux: Q/q without Enter, terminal echo/canonical restoration and sensor-failure exit restoration.
- Non-TTY behavior and complete-cycle display/log shutdown verification.
- Repeat timing runs, compiler/platform comparisons or additional sequences if useful.

The Windows input-handler syntax probe fails on missing `termios.h`; raw diagnostics are retained. This is an environment/platform boundary, not a failed core correctness check. No application port was implemented and no full-app execution is claimed. Existing candidate-confirmed historical terminal checks remain separately labeled.

Base source revision `7d89f59314252614e1480f021814c4cd3980506e`; dirty=true during collection. Source fingerprints and compiler/OS metadata are retained in JSON. No real aircraft data, aviation safety certification, GUI result, push, deployment or live KB ingestion is implied.
