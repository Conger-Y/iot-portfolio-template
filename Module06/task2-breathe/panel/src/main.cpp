#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

#define R1_PIN 25
#define G1_PIN 26
#define B1_PIN 27
#define R2_PIN 14
#define G2_PIN 21
#define B2_PIN 13
#define A_PIN  23
#define B_PIN  19
#define C_PIN  5
#define D_PIN  17
#define E_PIN  -1
#define LAT_PIN 4
#define OE_PIN  15
#define CLK_PIN 16

#define LINK_RX_PIN 32
#define LINK_TX_PIN 33

MatrixPanel_I2S_DMA *dma_display = nullptr;

uint8_t targetLevel = 15;
uint8_t currentHue  = 160;
unsigned long lastLinkMs = 0;
unsigned long lastFrameMs = 0;
String rxBuffer = "";

void hsvToRgb(uint8_t h, uint8_t s, uint8_t v, uint8_t &r, uint8_t &g, uint8_t &b) {
  uint8_t region = h / 43;
  uint8_t remainder = (h - (region * 43)) * 6;
  uint8_t p = (v * (255 - s)) >> 8;
  uint8_t q = (v * (255 - ((s * remainder) >> 8))) >> 8;
  uint8_t t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;
  switch (region) {
    case 0:  r = v; g = t; b = p; break;
    case 1:  r = q; g = v; b = p; break;
    case 2:  r = p; g = v; b = t; break;
    case 3:  r = p; g = q; b = v; break;
    case 4:  r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
}

void parseLinkLine(String line) {
  line.trim();
  if (line.length() < 3) return;
  char cmd = line.charAt(0);
  int val = line.substring(2).toInt();
  if (cmd == 'L') {
    targetLevel = constrain(val, 0, 100);
    lastLinkMs = millis();
    Serial.printf("RX Level: %d\n", targetLevel);
  } else if (cmd == 'H') {
    currentHue = constrain(val, 0, 255);
    lastLinkMs = millis();
    Serial.printf("RX Hue: %d\n", currentHue);
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN);

  HUB75_I2S_CFG::i2s_pins _pins = {
    R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN,
    A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN
  };
  HUB75_I2S_CFG mxconfig(32, 32, 1, _pins);
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(96);
  dma_display->clearScreen();
  Serial.println("Panel ready. Waiting for L/H on Serial2...");
}

void loop() {
  while (Serial2.available() > 0) {
    char c = (char)Serial2.read();
    if (c == '\n') {
      parseLinkLine(rxBuffer);
      rxBuffer = "";
    } else if (c != '\r') {
      if (rxBuffer.length() < 32) rxBuffer += c;
    }
  }

  if (millis() - lastLinkMs > 2000 && targetLevel > 15) {
    targetLevel = 15;
  }

  unsigned long now = millis();
  if (now - lastFrameMs >= 33) {
    lastFrameMs = now;

    float freq = 0.25f + (targetLevel / 100.0f) * 0.95f;
    float phase = (now / 1000.0f) * TWO_PI * freq;
    float breath = 0.5f * (1.0f + sinf(phase));

    float normEnergy = (0.15f + 0.85f * (targetLevel / 100.0f)) * (0.35f + 0.65f * breath);
    uint8_t val = (uint8_t)constrain((int)(normEnergy * 255.0f), 10, 255);

    uint8_t r, g, b;
    hsvToRgb(currentHue, 240, val, r, g, b);
    uint16_t color = dma_display->color565(r, g, b);

    dma_display->fillScreen(color);
    uint8_t coreVal = (uint8_t)constrain(val + 60, 20, 255);
    uint8_t cr, cg, cb;
    hsvToRgb((currentHue + 20) & 0xFF, 200, coreVal, cr, cg, cb);
    int radius = 3 + (int)(breath * 10.0f * (0.3f + 0.7f * targetLevel / 100.0f));
    dma_display->fillCircle(16, 16, radius, dma_display->color565(cr, cg, cb));
  }
}
