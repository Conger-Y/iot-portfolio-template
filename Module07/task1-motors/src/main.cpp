#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;
const int SERVO_PIN = 18; // 舵机橙色信号线接 D18

// 28BYJ-48 步进电机引脚 (IN1, IN2, IN3, IN4 -> D13, D12, D14, D27)
const int STEP_PINS[4] = {13, 12, 14, 27};
const int HALF_SEQ[8][4] = {
  {1,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,1,1,0},
  {0,0,1,0}, {0,0,1,1}, {0,0,0,1}, {1,0,0,1}
};

void stepMotor(int steps, bool halfStep) {
  int seqLen = halfStep ? 8 : 4;
  int stepInc = halfStep ? 1 : 2;
  int dir = (steps >= 0) ? 1 : -1;
  int total = abs(steps);
  static int idx = 0;

  for (int i = 0; i < total; i++) {
    idx = (idx + dir * stepInc + 8) % 8;
    for (int p = 0; p < 4; p++) digitalWrite(STEP_PINS[p], HALF_SEQ[idx][p]);
    delay(halfStep ? 2 : 3);
  }
}

void setup() {
  Serial.begin(115200);
  myServo.attach(SERVO_PIN, 500, 2500);
  myServo.writeMicroseconds(1500); // 默认中位

  for (int p = 0; p < 4; p++) pinMode(STEP_PINS[p], OUTPUT);
  delay(500);
  Serial.println("=== Task 1 Ready: send a0 / a90 / a180 / p1500 / f2048 / h4096 ===");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("a")) {
      int angle = cmd.substring(1).toInt();
      myServo.write(angle);
      Serial.print("[Servo] Angle = ");
      Serial.println(angle);
    } else if (cmd.startsWith("p")) {
      int us = cmd.substring(1).toInt();
      myServo.writeMicroseconds(us);
      Serial.print("[Servo] Pulse(us) = ");
      Serial.println(us);
    } else if (cmd.startsWith("f")) {
      int steps = cmd.substring(1).toInt();
      Serial.println("[Stepper] Full-step running...");
      stepMotor(steps, false);
      Serial.println("[Stepper] Done.");
    } else if (cmd.startsWith("h")) {
      int steps = cmd.substring(1).toInt();
      Serial.println("[Stepper] Half-step running...");
      stepMotor(steps, true);
      Serial.println("[Stepper] Done.");
    }
  }
}