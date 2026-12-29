---
id: ATM-ARC-001
title: System architecture
---
# System architecture

The desktop application owns one Qt event loop and one QML scene. The application entry point selects providers and exposes presentation state. Clock logic converts a single wall-clock instant into local display values. Glasgow uses Europe/London, New York uses America/New_York and Hyderabad uses Asia/Kolkata. Re-reading wall time on a tick handles sleep, suspend and wall-clock correction.

Indoor and outdoor providers feed the presentation layer. Hardware transports belong behind the indoor boundary. The scene consumes a bounded weather selection and renders a procedural backdrop. The foreground uses scalable type and preserves contrast across weather states. Reduced motion should leave an informative still scene.

The logical module map reserves src/core for shared value types, src/platform for OS adapters, src/graphics for native rendering glue and assets for distributable media as needed. Firmware, OS and Docker directories gain tracked content when corresponding work begins. [[ADR-001]] gives the rationale. [[Hardware-interfaces]] defines the integration boundary.
