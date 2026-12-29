---
id: ATM-ERR-002
title: Native control style rejected custom visuals
---
# Native control style rejected custom visuals

**Date and context** 2026-12-25, Windows x86-64, Qt 6.12.1. Atmos supplied custom background and contentItem components for a Qt Quick Controls Button.

**Expectation and observation** The button should instantiate with both custom items. The offscreen startup smoke test reported that the native style did not support these customisations and failed.

**Verified cause and resolution** The default native control style rejected those custom items. The QML now imports QtQuick.Controls.Basic explicitly.

**Verification** The import was verified in ui/Main.qml. See the [session record](../../intelligence/memory/episodic/Foundation.md) for the final smoke-test result.

**Prevention and reusable lesson** Choose a customisable control style explicitly when providing delegates. Exercise the actual QML scene in startup tests and inspect engine diagnostics. See [[Conventions]] and [[ADR-001]].
