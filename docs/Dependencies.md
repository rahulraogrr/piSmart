# Build and distribution dependencies

The Windows development kit uses one MSYS2 UCRT64 prefix for Windows x86-64 GCC, Qt Base, Qt Declarative, Qt Shader Tools, CMake and Ninja. Native builds on other systems need compatible C++20 and Qt 6 kits. See the [project README](../README.md) for build commands. Git maintains project history. Docker and QEMU are available for later work.

| Component | Use and licence considerations |
| --- | --- |
| Qt Core, GUI, QML and Quick | Runtime. Check each selected module and plugin in the exact Qt release. Essential modules have LGPLv3, GPL and commercial options. [Qt licensing](https://doc.qt.io/qt-6/licensing.html) |
| Qt Shader Tools | Build-time qsb is GPLv3 or commercial. Its separate runtime library has LGPLv3 or GPLv2 options since Qt 6.3, alongside commercial licensing. Inventory the tools and libraries actually shipped. [Qt Shader Tools](https://doc.qt.io/qt-6/qtshadertools-index.html) |
| GNU libstdc++ | GCC runtime uses GPLv3 with the GCC Runtime Library Exception. Check other copied MinGW runtime DLLs individually. [GCC library licence](https://gcc.gnu.org/onlinedocs/libstdc++/manual/license.html) |
| CMake | Build tool, BSD 3-Clause. [Kitware licensing](https://cmake.org/licensing/) |
| Ninja | Build tool, Apache-2.0. [Ninja licence](https://github.com/ninja-build/ninja/blob/master/COPYING) |

Before external distribution, inventory the exact libraries, plugins, fonts, platform runtime DLLs and third-party components in the package or image. Match their versions to the corresponding notices, licence texts and sources. Select and document the applicable Qt licensing route. Under LGPLv3, provide prominent notices and licence texts, make the corresponding Qt sources and changes available under the applicable terms, allow debugging of modified libraries and preserve users' ability to replace and run them. Embedded distribution can require installation information. Dynamic linking helps preserve replaceability. Packaging and licensing review remains a release task. [Qt LGPL obligations](https://www.qt.io/development/open-source-lgpl-obligations) · [Qt third-party components](https://doc.qt.io/qt-6/licenses-used-in-qt.html)
