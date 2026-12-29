---
id: ATM-ERR-001
title: QEMU native dependency failure
---
# QEMU native dependency failure

**Recorded** 2026-12-25. Original incident date unspecified. Evidence supplied by the project owner.

**Context and expectation** After MSYS2 UCRT64 installed QEMU 11.2.0, its ARM64 executable should print its version.

**Observed and evidence** The executable existed and returned exit code 127. Running cygcheck identified a missing libncursesw6.dll.

**Verified cause and resolution** The native dependency was missing. Installing mingw-w64-ucrt-x86_64-ncurses resolved the failure.

**Verification** QEMU subsequently printed its version. The current workspace survey also observed version 11.2.0.

**Prevention and reusable lesson** Inspect native dependencies in the matching MSYS2 environment when an installed program fails at launch. Record the DLL, package and version check. See [[Native-dependencies]] and [[Conventions]].
