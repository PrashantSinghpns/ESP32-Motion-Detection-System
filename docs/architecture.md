# Event handling

```mermaid
flowchart TD
    A[PIR rising edge] --> B[ISR task notification]
    B --> C[Alarm task]
    C --> D[LED and buzzer]
    C --> E[Latest timestamp queue]
    E --> F[Arduino loop]
    F --> G[Serial log]
    F --> H[Optional MQTT publish]
```

The interrupt only signals the task. Notifications accumulated before a wake-up count as one trigger. The task sleeps while idle and checks expiry every 20 ms while active. Unsigned subtraction handles a millisecond counter rollover.

Only the Arduino loop calls PubSubClient. A single-slot queue keeps the most recent event if networking blocks. The loop discards events at least five seconds old for MQTT and drops attempts when disconnected. MQTT uses QoS 0 and a non-retained payload. Publish success does not confirm subscriber delivery.

The client ID includes the chip identifier. MQTT attempts are spaced at least ten seconds apart while Wi-Fi is connected. Wi-Fi reconnection is delegated to the ESP32 core. Timing tests cover the alert policy, leaving ISR scheduling, Wi-Fi and broker behaviour for bench checks.
