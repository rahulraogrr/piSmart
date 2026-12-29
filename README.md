# Atmos

Atmos is an offline-capable native bedside display. The main clock shows Glasgow time with seconds. New York and Hyderabad use the same instant and their own time-zone rules. Outdoor weather and indoor readings are simulated in this release.

## Run on Windows

From this repository in PowerShell, using MSYS2 UCRT64 at its default location:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
.\scripts\dev.ps1 release
.\build\release\atmos.exe
```

Use **Display** for the seven weather conditions, day/night appearance, reduced motion and fullscreen. F11 toggles fullscreen. Escape dismisses settings or leaves fullscreen. Settings apply to the current session. Launch directly in bedside mode with `--fullscreen --reduced-motion`. Use `--size 1024x600` for a smaller window or `--provider mock --condition Snow` to select a simulation at startup. The clock uses the host system time.

## Prerequisites

Use a C++20 compiler, CMake 3.21 or later, Ninja and an ABI-compatible Qt 6.5 or later with Core, GUI, QML, Quick, Quick Controls Basic style, ShaderTools and Test. Keep the Qt platform and QML plugins from the same installation as its libraries. Windows developers using UCRT64 can install the build and runtime packages from the UCRT64 shell with:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base,qt6-declarative,qt6-shadertools}
```

For another Qt installation, put its tools on PATH and set `CMAKE_PREFIX_PATH` to the Qt installation prefix. Use the compiler that matches that Qt build.

## Build and verify

The PowerShell pipeline configures, builds and runs CTest. For individual steps or another host shell:

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
cmake --build --preset debug --target clean
```

The same commands accept `release`. On Linux and macOS with Ninja, run `./build/release/atmos` (if packaged as a macOS bundle, use the executable inside `atmos.app/Contents/MacOS`). Use release builds for comparisons. On Windows run:

```powershell
.\scripts\benchmark.ps1 active
.\scripts\benchmark.ps1 idle
```

Keep the benchmark window in front throughout each sample. Other hosts can run the release executable with `--benchmark --size 1280x800 --condition Clouds`. Add `--reduced-motion` to measure the static scene. Frame intervals measure Qt swap notifications. CPU uses one logical core as 100%. Working set is resident process memory sampled once per second.

## Engineering record

- [Constitution](AGENTS.md) and [role responsibilities](agents/README.md)
- [Engineering vault and roadmap](obsidian/Index.md)
- [Performance budgets](obsidian/performance/Budgets.md), [protocol](obsidian/performance/Benchmark-method.md) and [results](obsidian/performance/Results.md)
- [Working plan](intelligence/memory/working/M0-M1.md)

C++ owns timekeeping and reading provenance. QML owns presentation and input. An embedded shader generates the scenery without video, downloaded artwork or a network connection. Sensor acquisition, networking, device images and firmware belong to later milestones.
