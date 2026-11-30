#include <Arduino.h>
#include <M5Unified.h>
#include <math.h>

#define LINK_TX_PIN 1  // ?? Grove G1 -> MiniKit IO32 (RX)
#define LINK_RX_PIN 2  // ?? Grove G2 <- MiniKit IO33 (TX)

static constexpr size_t SAMPLE_COUNT = 256;
static constexpr uint32_t SAMPLE_RATE = 8000;
int16_t audioBuf[SAMPLE_COUNT];

float noiseFloor = 120.0f;
float agcPeak    = 1200.0f;
uint8_t lastHue  = 255;
unsigned long lastSendMs = 0;
unsigned long lastUiMs   = 0;

void setup() {
  auto cfg = M5.config();
  cfg.internal_mic = true;
  cfg.internal_spk = false;
  M5.begin(cfg);

  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN);

  M5.Display.setRotation(1);
  M5.Display.fillScreen(BLACK);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(10, 10);
  M5.Display.println("Task 2: StickS3");

  M5.Mic.begin();
}

void loop() {
  M5.update();

  uint8_t level = 0;
  if (M5.Mic.isEnabled()) {
    if (M5.Mic.record(audioBuf, SAMPLE_COUNT, SAMPLE_RATE)) {
      double mean = 0;
      for (size_t i = 0; i < SAMPLE_COUNT; i++) mean += audioBuf[i];
      mean /= SAMPLE_COUNT;

      double sumSq = 0;
      for (size_t i = 0; i < SAMPLE_COUNT; i++) {
        double v = audioBuf[i] - mean;
        sumSq += v * v;
      }
      float rms = sqrtf((float)(sumSq / SAMPLE_COUNT));

      if (rms > agcPeak) agcPeak = rms;
      else agcPeak = max(noiseFloor + 300.0f, agcPeak * 0.992f);

      float norm = (rms - noiseFloor) / (agcPeak - noiseFloor);
      norm = constrain(norm, 0.0f, 1.0f);
      level = (uint8_t)(norm * 100.0f);
    }
  }

  float ax = 0, ay = 0, az = 0;
  uint8_t hue = lastHue;
  if (M5.Imu.update()) {
    M5.Imu.getAccel(&ax, &ay, &az);
    float angle = atan2f(ay, ax);
    hue = (uint8_t)(((angle + PI) / TWO_PI) * 255.0f);
  }

  unsigned long now = millis();
  if (now - lastSendMs >= 50) {
    lastSendMs = now;
    Serial2.printf("L %u\n", level);
    if (abs((int)hue - (int)lastHue) >= 3) {
      lastHue = hue;
      Serial2.printf("H %u\n", hue);
    }
  }

  if (now - lastUiMs >= 100) {
    lastUiMs = now;
    M5.Display.fillRect(10, 45, 220, 75, BLACK);
    M5.Display.setCursor(10, 45);
    M5.Display.printf("Level: %3u %%\n", level);
    M5.Display.setCursor(10, 75);
    M5.Display.printf("Hue  : %3u\n", hue);
  }
}
