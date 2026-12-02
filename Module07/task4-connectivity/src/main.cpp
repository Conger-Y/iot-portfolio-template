#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// 1. 替换为你的 2.4GHz Wi-Fi 和手机 App 里的同一个 Broker 地址
const char* WIFI_SSID     = "REDMI";
const char* WIFI_PASSWORD = "12345678";
const char* MQTT_SERVER   = "broker.hivemq.com";
const int   MQTT_PORT     = 1883;

// 2. 与你手机面板截图完全一致的 Topic
const char* TOPIC_VALUE   = "hsbi/conger/m7";
const char* TOPIC_CMD     = "hsbi/conger/m7/cmd";

const int LED_PIN = 2; // ESP32 板载蓝色指示灯，用于验证手机下行控制

WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublishMs = 0;
float simValue = 20.0;

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  Serial.printf("[MQTT RX] %s -> %s\n", topic, msg.c_str());

  if (msg == "ON" || msg == "1") {
    digitalWrite(LED_PIN, HIGH);
  } else if (msg == "OFF" || msg == "0") {
    digitalWrite(LED_PIN, LOW);
  }
}

void ensureWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.printf("[WiFi] Connecting to %s", WIFI_SSID);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\n[WiFi] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
}

void ensureMqtt() {
  while (!mqttClient.connected()) {
    String clientId = "esp32-conger-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    Serial.printf("[MQTT] Connecting to %s:%d...\n", MQTT_SERVER, MQTT_PORT);
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("[MQTT] Connected!");
      mqttClient.subscribe(TOPIC_CMD);
    } else {
      Serial.printf("[MQTT] Failed (rc=%d), retry in 2s\n", mqttClient.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  ensureWiFi();
  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setCallback(onMqttMessage);
  ensureMqtt();
}

void loop() {
  ensureWiFi();
  if (!mqttClient.connected()) {
    ensureMqtt();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastPublishMs >= 2000) {
    lastPublishMs = now;

    // 模拟变化的传感器数值（纯数字字符串，直接匹配你手机面板）
    simValue += 0.5;
    if (simValue > 30.0) simValue = 20.0;

    char payload[16];
    snprintf(payload, sizeof(payload), "%.1f", simValue);

    bool ok = mqttClient.publish(TOPIC_VALUE, payload);
    Serial.printf("[MQTT TX] Topic: %s | Payload: %s (%s)\n", TOPIC_VALUE, payload, ok ? "OK" : "FAIL");
  }
}