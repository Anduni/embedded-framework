# Embedded Framework
A modular, event-driven C++ firmware project with a few components for an **ESP32** (PlatformIO + Arduino framework) that displays live indoor temperature/humidity alongside local outdoor weather forecasts on an I2C OLED display.

## Hardware & Wiring
Both the SH1106 OLED (`0x3C`) and the SHTC3 sensor (`0x70`) share the same 2-wire I2C bus.
| Component Pin | ESP32-WROOM-32 |
| :--- | :--- |
| **VCC / 3V3** | 3V3 |
| **GND** | GND |
| **SDA** | GPIO 21 |
| **SCL** | GPIO 22 |

This is meant as a small framework with base functionalities for appstate and event handling.  
It can be easily extended by inheriting from the base class `EventSystemUser`.
