#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "motion.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#define MQTT_HOST ""
#define MQTT_PORT 1883
#endif

constexpr int pir = 27, led = 2, buzzer = 4;
constexpr uint32_t retryMs = 10000;
constexpr char topic[] = "home/motion";
TaskHandle_t alarmTask;
QueueHandle_t events;
WiFiClient transport;
PubSubClient mqtt(transport);
char clientId[32];
bool onlineMode = false;

void IRAM_ATTR onMotion() {
    BaseType_t wake = pdFALSE;
    vTaskNotifyGiveFromISR(alarmTask, &wake);
    if (wake) portYIELD_FROM_ISR();
}

void handleMotion(void *) {
    Alert alert;
    bool previous = false;
    for (;;) {
        bool edge = ulTaskNotifyTake(pdTRUE, previous ? pdMS_TO_TICKS(20) : portMAX_DELAY) != 0;
        uint32_t now = millis();
        bool active = alert.update(now, edge);
        if (active != previous) {
            digitalWrite(led, active);
            digitalWrite(buzzer, active);
            previous = active;
        }
        if (edge) xQueueOverwrite(events, &now);
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(pir, INPUT);
    pinMode(led, OUTPUT);
    pinMode(buzzer, OUTPUT);
    digitalWrite(led, LOW);
    digitalWrite(buzzer, LOW);
    events = xQueueCreate(1, sizeof(uint32_t));
    if (!events || xTaskCreate(handleMotion, "alarm", 3072, nullptr, 2, &alarmTask) != pdPASS) {
        Serial.println("Alarm initialization failed");
        for (;;) delay(1000);
    }
    attachInterrupt(digitalPinToInterrupt(pir), onMotion, RISING);
    onlineMode = WIFI_SSID[0] && MQTT_HOST[0];
    if (!onlineMode) {
        Serial.println("Local alerts only");
        return;
    }
    snprintf(clientId, sizeof(clientId), "pir-%012llx",
             static_cast<unsigned long long>(ESP.getEfuseMac()));
    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    mqtt.setSocketTimeout(2);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
    static uint32_t lastAttempt = 0;
    static bool attempted = false;
    uint32_t stamp;
    if (onlineMode && WiFi.status() == WL_CONNECTED) {
        uint32_t now = millis();
        if (!mqtt.connected() && (!attempted || now - lastAttempt >= retryMs)) {
            attempted = true;
            lastAttempt = now;
            if (!mqtt.connect(clientId)) Serial.printf("MQTT state=%d\n", mqtt.state());
        }
        if (mqtt.connected()) mqtt.loop();
    }
    if (xQueueReceive(events, &stamp, pdMS_TO_TICKS(20)) == pdTRUE) {
        Serial.printf("Motion at %lu ms\n", static_cast<unsigned long>(stamp));
        if (onlineMode) {
            bool sent = WiFi.status() == WL_CONNECTED && mqtt.connected() &&
                        static_cast<uint32_t>(millis() - stamp) < Alert::holdMs &&
                        mqtt.publish(topic, "Motion Detected!");
            if (!sent) Serial.println("MQTT event dropped");
        }
    }
}
