---
id: ATM-HW-001
title: Hardware interfaces
---
# Hardware interfaces

The initial indoor provider supplies simulated temperature in °C and relative humidity in percent. An explicit selection at application startup determines the provider. Physical hardware is unnecessary for unit tests or the first demo.

For Milestone 2, an ESP32 USB serial adapter should validate units and range before publishing a reading with an observation time and state. A disconnect must make the displayed freshness visible and preserve offline clocks. Test truncated messages, invalid readings, reconnection and stale expiry before connecting actual hardware. Future Linux GPIO/I2C/SPI and network adapters should conform to the same boundary. Wire protocol, baud rate, retry policy and sensor model remain open until hardware selection. See [[Architecture]].
