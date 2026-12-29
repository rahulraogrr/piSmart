# Project Atmos engineering constitution

This constitution governs every agent, implementation, review, test and architectural decision. Agents may change this file only with explicit human approval. Material architecture changes also require human approval. Record evidence and evaluate a proposed rule before adopting it.

## Product and performance

Build an original, polished, readable bedside display within embedded resource budgets. Treat RAM, storage, CPU cycles, allocations, copies and GPU work as finite. Constraints apply on the development host as well as on the target.

- Prefer simple, deterministic, maintainable native implementations with few dependencies. Measure the workload before selecting more elaborate algorithms or optimisations.
- Preserve correctness, memory safety and reliability in every optimisation. Use RAII, explicit ownership, value semantics and data structures suited to measured access patterns.
- Minimise hot-path allocations, temporary objects and copies. Bound caches, buffers and queues.
- Use event-driven updates. Justify additional threads and polling. Eliminate busy-waiting. Keep blocking operations off the UI thread.
- Limit rendering, layout work and overdraw. Reduce or suspend animation while the display is inactive. Respect reduced-motion settings.
- Design for offline timekeeping and safe recovery. Disclose the provenance and freshness of every reading. Select hardware providers explicitly.
- Use C++20, Qt 6 Quick/QML and CMake. Keep platform dependencies at the edges. Add an external runtime, service, database or IPC boundary only when a concrete requirement justifies its measured cost.
- Apply the budgets and protocol in [performance](obsidian/performance/Budgets.md). Record configuration and provenance for measured results. Use QEMU for functional validation. Build evidence for real ARM graphics and power behaviour on physical hardware.

## Work cycle

For each substantial task, establish requirements, retrieve relevant decisions and lessons, record a plan and acceptance criteria, implement, build and test, measure applicable budgets, review quality, reflect on failures, capture reusable lessons, propose evidence-backed procedural improvements and record the verified outcome. Identify skipped checks and unresolved issues. Preserve failing tests and original budgets.

Use the role responsibilities under [agents](agents/README.md) as review stages or delegate when authorised. Keep the [engineering vault](obsidian/Index.md) current. Keep one canonical note per fact and mark superseded lessons. Store concise evidence and procedures. Exclude transcripts, hidden reasoning, credentials and bulk logs. Obtain approval before installing software or changing system configuration.
