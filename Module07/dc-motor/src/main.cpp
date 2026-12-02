#include <Arduino.h>

const int M1_A = 3;
const int M1_B = 5;

void setup() {
  Serial.begin(115200);
  pinMode(M1_A, OUTPUT);
  pinMode(M1_B, OUTPUT);
  digitalWrite(M1_A, LOW);
  digitalWrite(M1_B, LOW);
  delay(1000);
  Serial.println("=== DC Motor M1 Ready: send f / r / s / p130 ===");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "f") {
      analogWrite(M1_A, 255);
      analogWrite(M1_B, 0);
      Serial.println("[M1] Forward (D3=HIGH, D5=LOW, 100%)");
    } else if (cmd == "r") {
      analogWrite(M1_A, 0);
      analogWrite(M1_B, 255);
      Serial.println("[M1] Reverse (D3=LOW, D5=HIGH, 100%)");
    } else if (cmd == "s") {
      analogWrite(M1_A, 0);
      analogWrite(M1_B, 0);
      Serial.println("[M1] Stop (D3=LOW, D5=LOW)");
    } else if (cmd.startsWith("p")) {
      int pwm = constrain(cmd.substring(1).toInt(), 0, 255);
      analogWrite(M1_A, pwm);
      analogWrite(M1_B, 0);
      Serial.print("[M1] PWM Speed = ");
      Serial.println(pwm);
    }
  }
}
