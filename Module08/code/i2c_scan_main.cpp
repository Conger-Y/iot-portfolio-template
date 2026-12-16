#include <Arduino.h>
#include <M5Unified.h>
#include <Wire.h>

// I2C scan on the M5StickC-S3 (R19). Every 5 s it scans both buses and
// prints the addresses on the serial port and the screen.
//
// Internal bus: G47 (SDA), G48 (SCL). M5Unified uses it for the IMU and the
//   power chip, so we scan it with M5.In_I2C.
// Grove port:   G9 (SDA, yellow), G10 (SCL, white). Free, we use Wire.

#define GROVE_SDA  9
#define GROVE_SCL  10
#define I2C_FREQ   100000
#define SCAN_PERIOD_MS 5000

// Serial output that never waits (see firmware/hand/src/log.h).
static void say(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char *fmt, ...) {
  char line[128];
  va_list args;
  va_start(args, fmt);
  int n = vsnprintf(line, sizeof(line), fmt, args);
  va_end(args);
  if (n <= 0) return;
  if (n >= (int)sizeof(line)) n = sizeof(line) - 1;
  if (Serial.availableForWrite() < n) return;
  Serial.write((const uint8_t *)line, n);
}

// One register (8 bit) from a device on the internal bus.
static uint8_t readInternal(uint8_t addr, uint8_t reg) {
  return M5.In_I2C.readRegister8(addr, reg, I2C_FREQ);
}

// One register (8 bit) from a device on the Grove port. -1 = no answer.
static int readGrove(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom((int)addr, 1) != 1) return -1;
  return Wire.read();
}

// Verified R19: read ID register per sensor (BMI270 0x24, VL53L0X 0xEE).
//   BMI270 (internal bus) and VL53L0X (Grove port): find the ID register and
//   the value it must have in the datasheets, then for example
//     say("BMI270 id 0x%02X (datasheet: 0x..)\n", readInternal(addr, reg));
//   Write the addresses, the registers and the values into docs/.
//   Also name every address the scan finds (the StickS3 page lists the
//   internal chips).
static void readIds() {
  // 1. 内部总线上的 BMI270 (地址 0x68, CHIP_ID 寄存器 0x00, 期望值 0x24)
  uint8_t bmiId = readInternal(0x68, 0x00);
  say("  BMI270  (0x68) reg 0x00 = 0x%02X (datasheet: 0x24) -> %s\n",
      bmiId, (bmiId == 0x24) ? "OK" : "MISMATCH");

  // 2. Grove 接口上的 VL53L0X (地址 0x29, Model ID 寄存器 0xC0, 期望值 0xEE)
  int tofId = readGrove(0x29, 0xC0);
  if (tofId < 0) {
    say("  VL53L0X (0x29) reg 0xC0 = no answer (check Grove plug)\n");
  } else {
    say("  VL53L0X (0x29) reg 0xC0 = 0x%02X (datasheet: 0xEE) -> %s\n",
        (uint8_t)tofId, (tofId == 0xEE) ? "OK" : "MISMATCH");
  }

  // 3. 标注内部总线上其余芯片名称 (R19 要求命名扫描到的所有地址)
  say("  Internal chips: 0x18=ES8311 (audio), 0x68=BMI270 (IMU), 0x6E=M5PM1 (PMIC)\n");
}
static void scan() {
  auto &d = M5.Display;
  d.fillScreen(TFT_BLACK);
  d.setTextSize(2);
  d.setCursor(0, 0);
  d.setTextColor(TFT_CYAN);
  d.println("I2C scan");

  // Internal bus
  bool found[120] = {false};
  M5.In_I2C.scanID(found, I2C_FREQ);
  say("internal (G47 SDA, G48 SCL):");
  d.setTextColor(TFT_WHITE);
  d.println("internal:");
  for (int addr = 0x08; addr < 0x78; addr++) {
    if (!found[addr]) continue;
    say(" 0x%02X", addr);
    d.printf(" %02X", addr);
  }
  say("\n");
  d.println();

  // Grove port
  say("grove (G9 SDA, G10 SCL):");
  d.println("grove:");
  int count = 0;
  for (int addr = 0x08; addr < 0x78; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() != 0) continue;
    say(" 0x%02X", addr);
    d.printf(" %02X", addr);
    count++;
  }
  say(count ? "\n" : " nothing\n");
  if (!count) d.print(" nothing");

  readIds();
}

void setup() {
  auto cfg = M5.config();
  cfg.internal_spk = false;
  cfg.internal_mic = false;
  M5.begin(cfg);  // also turns on the 5 V output of the Grove port
  M5.Display.setRotation(0);
  Serial.begin(115200);
  Wire.begin(GROVE_SDA, GROVE_SCL, I2C_FREQ);
}

void loop() {
  static uint32_t nextScan = 0;
  if ((int32_t)(millis() - nextScan) >= 0) {
    nextScan = millis() + SCAN_PERIOD_MS;
    scan();
  }
  delay(10);
}
