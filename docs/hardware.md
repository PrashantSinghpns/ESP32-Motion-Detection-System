# ESP32 DevKit connections

| Signal | GPIO | Interface |
|---|---|---|
| HC-SR501 OUT | 27 | Rising edge, 3.3 V logic |
| LED | 2 | Active high through a series resistor or compatible onboard LED |
| Active buzzer module | 4 | Active high, 3.3 V compatible driver input |

Use a shared ground and power each module according to its own specifications. Check the PIR output level before connecting it. Use a driver stage for a bare buzzer. GPIO2 can affect boot configuration, so move the LED to a free output in [main.cpp](../src/main.cpp) if required by the board.

For repeatable tests, reduce the PIR hold time and allow OUT to return low before the next trigger. Sensor warm-up can produce initial alerts.
