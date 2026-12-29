# Initial Windows host inventory

Survey recorded 2026-12-25 in the selected, initially empty Windows x86-64 workspace. The installed MSYS2 prefix is C:\msys64\ucrt64. Git 2.55.0.windows.5 and Docker CLI 29.9.3 were on PATH. The QEMU ARM64 executable in the UCRT64 prefix printed version 11.2.0. Microsoft Visual C++ toolset 14.51 is present. Docker daemon availability and macOS, Linux and physical target builds were outside this survey.

The UCRT64 GCC, CMake, Ninja and Qt development packages were missing at inspection. After owner approval, the UCRT64 installation provided GCC 16.2, CMake 4.5.2, Ninja 1.13.2 and Qt 6.12.1. The [README](../README.md) gives the build workflow and the [dependency inventory](Dependencies.md) covers distribution considerations.
