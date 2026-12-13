# ESP32 motion detector

[![Firmware checks](https://github.com/PrashantSinghpns/ESP32-Motion-Detection-System/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/PrashantSinghpns/ESP32-Motion-Detection-System/actions/workflows/ci.yml)

![PIR motion input, local ESP32 alarm and optional MQTT notification](docs/system.png)

*AI-generated concept illustration. Use the project pin map for connections.*

A PIR rising edge wakes a FreeRTOS task that drives a local LED and buzzer. Each new trigger extends the alarm by five seconds. An optional MQTT publisher runs separately so a stalled broker connection cannot hold the local outputs on.

## Run locally

1. Install PlatformIO Core and connect an ESP32 DevKit with the [sensor and indicators](docs/hardware.md).
2. Run `pio run` to compile, then `pio run -t upload` and `pio device monitor` at 115200 baud.
3. Wait for the PIR to settle. Walk across the sensor and look for `Motion at … ms`. The alarm clears five seconds after the last processed rising edge. A continuously high input generates only one edge.

The default build works offline. For MQTT, copy [include/secrets.example.h](include/secrets.example.h) to `include/secrets.h`, set the Wi-Fi and broker fields, then rebuild and upload. Keep the local file and compiled firmware private.

```sh
mosquitto_sub -h 192.168.1.10 -t home/motion -v
# Expected on a fresh event
# home/motion Motion Detected!
```

Use an isolated test network. This example uses plaintext MQTT without broker authentication. Events are best effort, with no offline replay. See [task ownership and failure cases](docs/architecture.md).

## Bench checks

| Exercise | Expected observation |
|---|---|
| Trigger twice three seconds apart, returning LOW between edges | Alarm stays on until about eight seconds from the first trigger |
| Stop the broker and trigger motion | Local alarm still runs and clears |
| Restart the broker | After reconnection, a new event appears on the subscriber |

[Project photo 1](images/image%201.jpg) · [Project photo 2](images/image%202.jpg)

## Run the host tests

From the repository root with GCC installed

```sh
g++ -std=c++11 -Wall -Wextra -Werror tests/test.cpp -o check.out
./check.out
```
