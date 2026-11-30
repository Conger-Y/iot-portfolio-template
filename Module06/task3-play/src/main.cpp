#include <Arduino.h>
#include <M5Unified.h>
#include <math.h>

uint32_t hsvToRgb565(uint8_t h, uint8_t s, uint8_t v) {
  uint8_t region = h / 43;
  uint8_t remainder = (h - (region * 43)) * 6;
  uint8_t p = (v * (255 - s)) >> 8;
  uint8_t q = (v * (255 - ((s * remainder) >> 8))) >> 8;
  uint8_t t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;
  uint8_t r, g, b;
  switch (region) {
    case 0:  r = v; g = t; b = p; break;
    case 1:  r = q; g = v; b = p; break;
    case 2:  r = p; g = v; b = t; break;
    case 3:  r = p; g = q; b = v; break;
    case 4:  r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
  return M5.Display.color565(r, g, b);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  M5.Speaker.setVolume(160);
}

void loop() {
  M5.update();

  float ax = 0, ay = 0, az = 0;
  M5.Imu.getAccelData(&ax, &ay, &az);

  // 将左右倾斜加速度 (-1.0g ~ +1.0g) 映射到 0.0 ~ 1.0
  float norm = constrain((ay + 1.0f) * 0.5f, 0.0f, 1.0f);
  uint8_t hue = (uint8_t)(norm * 255.0f);
  uint16_t freq = (uint16_t)(220.0f + norm * 660.0f); // 220Hz (A3) ~ 880Hz (A5)

  bool playing = M5.BtnA.isPressed();
  if (playing) {
    M5.Speaker.tone(freq, 60);
  } else {
    M5.Speaker.stop();
  }

  uint32_t bg = hsvToRgb565(hue, 230, playing ? 255 : 90);
  M5.Display.fillScreen(bg);
  M5.Display.setTextColor(TFT_WHITE, bg);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(12, 16);
  M5.Display.printf("TILT THEREMIN");
  M5.Display.setCursor(12, 48);
  M5.Display.printf("Pitch: %u Hz", freq);
  M5.Display.setCursor(12, 80);
  M5.Display.printf(playing ? "[ PLAYING ]" : "Hold BtnA!");

  delay(25);
}
