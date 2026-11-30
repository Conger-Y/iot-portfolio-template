#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

#define R1_PIN 25
#define G1_PIN 26
#define B1_PIN 27
#define R2_PIN 14  // TMS
#define G2_PIN 12  // TDI
#define B2_PIN 13  // TCK
#define A_PIN  23
#define B_PIN  19
#define C_PIN  5
#define D_PIN  17
#define E_PIN  -1  // 32x32 1/16 ?????? E ?
#define LAT_PIN 4
#define OE_PIN  15 // TDO
#define CLK_PIN 16

MatrixPanel_I2S_DMA *dma_display = nullptr;

void drawFourCorners() {
  dma_display->setBrightness8(64); // ?????? 25%
  dma_display->clearScreen();
  // ???????????????
  dma_display->fillRect(0,  0,  8, 8, dma_display->color565(255, 0, 0));
  dma_display->fillRect(24, 0,  8, 8, dma_display->color565(0, 255, 0));
  dma_display->fillRect(0,  24, 8, 8, dma_display->color565(0, 0, 255));
  dma_display->fillRect(24, 24, 8, 8, dma_display->color565(255, 255, 255));
  dma_display->drawRect(0, 0, 32, 32, dma_display->color565(80, 80, 80));
  Serial.println("Mode: 4-Corner Test (25% brightness)");
}

void showFullWhite(uint8_t percent) {
  uint8_t val = map(percent, 0, 100, 0, 255);
  dma_display->setBrightness8(val);
  dma_display->fillScreen(dma_display->color565(255, 255, 255));
  Serial.printf("Mode: Full White %d%% (brightness8 = %d)\n", percent, val);
}

void setup() {
  Serial.begin(115200);

  HUB75_I2S_CFG::i2s_pins _pins = {
    R1_PIN, G1_PIN, B1_PIN, R2_PIN, G2_PIN, B2_PIN,
    A_PIN, B_PIN, C_PIN, D_PIN, E_PIN, LAT_PIN, OE_PIN, CLK_PIN
  };
  HUB75_I2S_CFG mxconfig(32, 32, 1, _pins);

  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  drawFourCorners();

  Serial.println("Send 'test', '25', '50', '75', or '100' in Serial Monitor.");
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "test") drawFourCorners();
    else if (cmd == "25") showFullWhite(25);
    else if (cmd == "50") showFullWhite(50);
    else if (cmd == "75") showFullWhite(75);
    else if (cmd == "100") showFullWhite(100);
  }
}
