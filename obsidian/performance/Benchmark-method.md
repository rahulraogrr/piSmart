---
id: ATM-PERF-002
title: Benchmark methodology
---
# Benchmark methodology

Record the revision or working-tree identity, date, hardware including GPU, OS build, display mode and refresh rate, Qt and compiler versions, build type and flags, renderer/backend, power mode, launch arguments, timer source and workload for each result. Label each run host, emulated or physical target. Record unknown fields explicitly.

For an active baseline use a visible window at a specified size, fixed weather, motion enabled and a stable foreground workload. Warm up the renderer. Record elapsed sample duration, number of frames, median and p95 frame interval and count beyond 16.67 ms. State which event defines a frame. Presentation intervals include compositor and scheduling effects. For idle measurements specify reduced motion, window visibility and seconds updates. Calculate process CPU from process CPU time divided by elapsed wall time and state whether one core or the machine is 100%. Record working set or RSS and peak separately with units.

Time startup from process launch to first presented frame when available. Specify warm or cold launch and run several repetitions. Use a separate soak for growth, leak detection and failure recovery. Measure power-on to usable UI, RAM and installed image footprint on the physical target. QEMU can validate boot paths and functional behaviour.

Compare repeated Release runs against [[Results]] on matched hardware and settings. Investigate budget breaches or differences exceeding run-to-run spread. Attach before/after evidence and retain failed observations. A debug or software-rendered run should have its own series.
