# Windows x86-64 host baseline · 2026-12-25

Measured the Milestone 1 working tree on the Beelink SER9 Max, AMD Ryzen AI 7 350, Radeon 860M, 32 GB (owner inventory), Windows 11 26H2 build 26300, Balanced power plan. DELL P2422HE, 60 Hz, 1280×800 window, device pixel ratio 1, Qt Quick threaded Direct3D 11 backend. Driver revision and background load were not captured. UCRT64 GCC 16.2.0, Qt 6.12.1, Ninja 1.13.2 and CMake 4.5.2. Release C++ flags include `-O3 -DNDEBUG`.

The following table records three alternating pairs of launches. Each used simulated Clouds, day appearance, three live clocks and a visible foreground window. Reduced motion freezes the weather shader and leaves the seconds display ticking. The Qt pipeline disk cache was disabled. OS and graphics driver caches were uncontrolled. A preliminary launch ended in a different weather condition and was excluded.

| Run | CPU, % of one core | Max sampled working set, MB | Main entry to first swap, ms | Swap intervals | Median, ms | p95, ms | Max, ms | Intervals >16.67 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Active 1 | 6.15 | 91.5 | 224 | 598 | 16.65 | 17.30 | 18.42 | 282 |
| Reduced 1 | 0.17 | 91.3 | 247 | 9 | 1000.13 | 1000.46 | 1017.13 | 9 |
| Active 2 | 7.19 | 91.2 | 344 | 598 | 16.67 | 17.35 | 18.42 | 302 |
| Reduced 2 | 0.34 | 91.9 | 447 | 9 | 999.64 | 1000.75 | 1002.06 | 9 |
| Active 3 | 9.78 | 91.6 | 258 | 599 | 16.67 | 17.87 | 18.90 | 298 |
| Reduced 3 | 0.86 | 92.0 | 791 | 9 | 1000.58 | 1000.97 | 1000.98 | 9 |

After two seconds of warmup, the application timestamps Qt frameSwapped notifications using QElapsedTimer for approximately ten seconds. These intervals include scheduling and presentation. They do not isolate GPU execution time. The startup interval begins inside main and omits OS process creation. The script measures process CPU time across roughly nine seconds and samples working set once per second. Sampled memory excludes dedicated GPU allocations. The 16.67 ms comparison applies to continuous animation; a one-second interval is expected during reduced motion.

## Reproduce

```powershell
.\scripts\dev.ps1 release
$env:QSG_RHI_DISABLE_DISK_CACHE = '1'
$env:QML_DISK_CACHE_PATH = "$PWD/build/qml-cache"
foreach ($pair in 1..3) {
    .\scripts\benchmark.ps1 active
    .\scripts\benchmark.ps1 idle
}
```

For regression review compare the three new rows for each workload to this range and the [engineering budgets](../obsidian/performance/Budgets.md). Investigate repeated increases in p95, missed refresh periods, CPU time or working set under matched conditions. Active swaps clustered around 60 Hz, with p95 above the 16.67 ms target on every run. Idle CPU and sampled application memory stayed below their host targets. Physical ARM graphics, power, boot, image size, leak freedom and 24/7 stability remain unmeasured.
