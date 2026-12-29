---
id: ATM-LSN-001
title: Diagnosing native dependencies
---
# Diagnosing native dependencies

**Status** Verified for the incident in [[QEMU-loader]].

When an installed UCRT64 executable fails before printing its version, capture the exit code, inspect the full executable path with cygcheck, and identify the package providing each missing DLL. Verify that the package matches the executable's MSYS2 prefix. Following approval for installation, repeat the original command and record the outcome. Exit code 127 alone is insufficient to identify a specific missing library.
