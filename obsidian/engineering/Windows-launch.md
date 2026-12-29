---
id: ATM-ENG-002
title: Launching Atmos on Windows
verified: 2026-12-25
platform: Windows x86-64
---
# Launching Atmos on Windows

Double-click **Atmos** on the Windows desktop. The shortcut opens the local Release build. Run the [build pipeline](../../README.md) again if the build directory has been cleaned.

| Shortcut property | Verified value |
| --- | --- |
| Target | `C:\rahul\electronics\bedside\software\build\release\atmos.exe` |
| Start in | `C:\msys64\ucrt64\bin` |

Windows uses the working directory to find the installed UCRT64 runtime libraries. Keep this directory pointed at the trusted toolchain installation. Moving the repository or toolchain requires updating the corresponding shortcut property. The Windows CMake target uses `WIN32_EXECUTABLE` to open the GUI without a console.

## PowerShell launch failure

On 2026-12-25, launching `.\build\release\atmos.exe` from `C:\Windows\System32` produced `CommandNotFoundException`. The relative path resolved under System32. Adding Qt to PATH could only help after PowerShell found the executable. Use the shortcut or the following command from any PowerShell directory.

```powershell
Start-Process -FilePath 'C:\rahul\electronics\bedside\software\build\release\atmos.exe' -WorkingDirectory 'C:\msys64\ucrt64\bin'
```

The Release rebuild passed all three CTest suites. Launching the shortcut with only Windows and System32 on the test process PATH produced a responding Atmos window. Check executable resolution before investigating [[Native-dependencies]].
