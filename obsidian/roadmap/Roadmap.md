---
id: ATM-ROAD-001
title: Roadmap and development status
---
# Roadmap and development status

| Milestone | Delivery gate |
| --- | --- |
| 0 · Engineering foundation | Repository, constitution, roles, vault, environment survey and measurement protocol |
| 1 · Native application | Offline clocks, responsive UI, labelled simulation, animated weather, tests and initial host measurements |
| 2 · Live data and hardware | Live outdoor weather, ESP32 serial input, freshness, fault handling and reconnect tests |
| 3 · Portability | Native x86-64 and ARM64 builds, macOS validation and QEMU functional tests |
| 4 · Atmos OS | Minimal bootable Linux, automatic launch, footprint and boot measurements |
| 5 · Physical product | Touchscreen, sensors, audio, power and graphics measured on selected ARM hardware |

Only milestones 0 and 1 are in scope for the first session. See the [initial session record](../../intelligence/memory/episodic/Foundation.md) for the verification status and [[Results]] for baseline evidence. Complete open first-session checks before starting live data integration.

The foundation and Windows native application are implemented and tested. The next feature milestone is live weather and ESP32 serial data. Carry the measured frame pacing, physical hardware budgets and long-duration reliability checks forward as open engineering work.
