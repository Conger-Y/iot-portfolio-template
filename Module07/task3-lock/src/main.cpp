#include <Arduino.h>

const int LOCK_PIN = 26;

// 若你的继电器/驱动模块是低电平触发，将 ACTIVE_HIGH 改为 false
const bool ACTIVE_HIGH = true;

// 安全保护：单次最长连续通电时间（ms），超时自动断电防过热
const unsigned long MAX_ENERGIZE_MS = 5000;

bool lockEnergized = false;
unsigned long energizedStartMs = 0;

void setLockState(bool energize) {
  lockEnergized = energize;
  if (energize) {
    energizedStartMs = millis();
    digitalWrite(LOCK_PIN, ACTIVE_HIGH ? HIGH : LOW);
    Serial.println("[LOCK] ENERGIZED (ON) - Auto-release in 5.0s");
  } else {
    digitalWrite(LOCK_PIN, ACTIVE_HIGH ? LOW : HIGH);
    Serial.println("[LOCK] DE-ENERGIZED (OFF)");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LOCK_PIN, OUTPUT);
  setLockState(false);

  delay(400);
  Serial.println("=== Task 3 12V Lock Ready ===");
  Serial.println("Commands: 'o' = Energize (with 5s timeout), 'c' = Cut power immediately");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'o' || cmd == 'O') {
      setLockState(true);
    } else if (cmd == 'c' || cmd == 'C') {
      setLockState(false);
    }
  }

  // 超时保护联锁：超过 MAX_ENERGIZE_MS 自动切断驱动输出
  if (lockEnergized && (millis() - energizedStartMs >= MAX_ENERGIZE_MS)) {
    Serial.println("[SAFETY] Energize timeout reached -> Auto OFF");
    setLockState(false);
  }

  delay(50);
}