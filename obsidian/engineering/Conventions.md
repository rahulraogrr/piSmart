---
id: ATM-ENG-001
title: Coding conventions
---
# Coding conventions

Represent clock instants explicitly and convert to named time zones at the edge. Derive local weekday and date from the same instant as the displayed time. Keep input validation next to the source. Use clear names and units for temperature, humidity, wind and duration.

Use RAII for native resources and parent ownership where Qt owns objects. Emit change notifications only for changed values. Put deterministic conversions in code testable without a window. Exercise the actual QML entry point separately. Keep fallible I/O off the UI thread and bound its buffers. See [[Constitution]] and [[Hardware-interfaces]].
