#include <Arduino.h>
#include <ESP32Servo.h>

const int TRIG_PIN  = 5;
const int ECHO_PIN  = 18;
const int SERVO_PIN = 13;

// 迟滞死区阈值（单位：cm）
const float THRESHOLD_OPEN  = 15.0;  // 距离 < 15.0 cm 触发开启
const float THRESHOLD_CLOSE = 22.0;  // 距离 > 22.0 cm 才复位关闭（中间 7 cm 为防抖死区）

const int ANGLE_CLOSED = 0;
const int ANGLE_OPEN   = 90;

Servo gateServo;
bool isGateOpen = false;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) {
    return -1.0;
  }
  return (duration * 0.0343f) / 2.0f;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  gateServo.attach(SERVO_PIN, 500, 2400);
  gateServo.write(ANGLE_CLOSED);

  delay(500);
  Serial.println("=== Task 2 Ultrasonic Loop Ready (Open < 15cm, Close > 22cm) ===");
}

void loop() {
  float dist = readDistanceCm();

  // 安全联锁：回波超时（断线）或超量程时强制退回安全关闭位
  if (dist < 0 || dist > 400.0) {
    if (isGateOpen) {
      isGateOpen = false;
      gateServo.write(ANGLE_CLOSED);
    }
    Serial.println("[SAFETY] Echo timeout / out-of-range -> Forced CLOSED (0 deg)");
    delay(200);
    return;
  }

  // 带迟滞死区的闭环状态机
  if (!isGateOpen && dist < THRESHOLD_OPEN) {
    isGateOpen = true;
    gateServo.write(ANGLE_OPEN);
    Serial.printf("[ACTION] Dist = %.1f cm (< %.1f) -> OPEN (90 deg)\n", dist, THRESHOLD_OPEN);
  } else if (isGateOpen && dist > THRESHOLD_CLOSE) {
    isGateOpen = false;
    gateServo.write(ANGLE_CLOSED);
    Serial.printf("[ACTION] Dist = %.1f cm (> %.1f) -> CLOSED (0 deg)\n", dist, THRESHOLD_CLOSE);
  } else {
    Serial.printf("[HOLD]   Dist = %.1f cm | State = %s\n", dist, isGateOpen ? "OPEN (90)" : "CLOSED (0)");
  }

  delay(150);
}
