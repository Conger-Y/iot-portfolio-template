# Module 08 — Task C: Hardware Verification, Sensor Calibration & Power Measurement

## 1. Team Architecture & Repository Navigation
This module documents **Part C (Hardware Verification & Empirical Measurements)** of our four-person group project **`mc-motion-controller`** (Motion-Controlled Minecraft 1.21.1 Interface). To inspect the complete system and my teammates' repositories, use the direct links below:

| Role / Module | Teammate | Scope & Responsibilities | Repository & Code Links |
|---|---|---|---|
| **Core & Hub** | Haoxuan Liang | System architecture, ESP-NOW protocol, Hub Stick firmware, PC Python bridge & Minecraft server | [Fork Repository](https://github.com/yusuaois/mc-motion-controller) · [Hub Firmware](https://github.com/yusuaois/mc-motion-controller/tree/main/firmware/hub) · [PC Bridge](https://github.com/yusuaois/mc-motion-controller/tree/main/pc-bridge) · [Protocol Docs](https://github.com/yusuaois/mc-motion-controller/blob/main/docs/protocol.md) |
| **Task A** | Sihan Liu | Shared hand firmware base, IMU motion/gesture detection & Left-hand controller logic | [Fork Repository](https://github.com/liusihan54/mc-motion-controller) · [Hand Firmware](https://github.com/liusihan54/mc-motion-controller/tree/main/firmware/hand) · [Hand README](https://github.com/liusihan54/mc-motion-controller/blob/main/firmware/hand/README.md) |
| **Task B** | Hongye Xu | Right-hand controller logic, ToF distance gesture integration & WS2812B feedback | [Fork Repository](https://github.com/Hunk-501/mc-motion-controller) · [Hand Firmware](https://github.com/Hunk-501/mc-motion-controller/tree/main/firmware/hand) · [Team Split Docs](https://github.com/Hunk-501/mc-motion-controller/blob/main/docs/team.md) |
| **Task C (Mine)** | **Conger Yang** | I2C bus scan & ID register checks (R19), VL53L0X ToF ruler calibration, WS2812B current/power measurement (R20) | [I2C Scan Code](code/i2c_scan_main.cpp) · [ToF Raw Log](tof_raw_log.csv) · [Requirements Docs](https://github.com/yusuaois/mc-motion-controller/blob/main/docs/requirements.md) |

---

## 2. My Hardware Setup (Task C)
- **Target Microcontroller:** M5StickS3 (ESP32-S3, Right-Hand Unit)
- **Sensors & Actuators:**
  - Internal 6-Axis IMU: BMI270 (I2C address `0x68`)
  - External Time-of-Flight (ToF) Sensor: VL53L0X via Grove I2C (`0x29`)
  - External Addressable LED Strip: 8x WS2812B (`G5` -> `DIN`, `GND` -> `GND`, `EXT5V` -> `5V`)

## 3. R19 Hardware Register Verification ([`code/i2c_scan_main.cpp`](code/i2c_scan_main.cpp))
- Scanned the I2C bus and verified hardware ID registers via `firmware/tools/i2c-scan`:
  - **BMI270 (`0x68`):** Chip ID register `0x00` returned `0x24` (**PASS**)
  - **VL53L0X (`0x29`):** Model ID register `0xC0` returned `0xEE` (**PASS**)

## 4. VL53L0X Distance Calibration ([`tof_raw_log.csv`](tof_raw_log.csv))
- Calibrated the VL53L0X ToF distance sensor against a physical reference ruler across three target distances (`48.0 mm`, `163.08 mm`, and `279.4 mm`) at 50 Hz sampling rate, logging raw telemetry into [`tof_raw_log.csv`](tof_raw_log.csv) and documenting the full error table in `docs/requirements.md`.

## 5. R20 WS2812B Current & Power Measurement (EXT5V Rail)
- Measured in series on the 5 V supply rail (`EXT5V`) using a digital multimeter on the `10 A DC` range (`0.01 A` resolution):

| Mode / Command | Active LEDs | Brightness | Measured Current | Power at 5 V | Notes |
|---|---|---|---|---|---|
| `I0` (Idle) | 0 / 8 | — | 0.00 A (< 10 mA) | < 50 mW | Below 10 A range resolution floor |
| `I50` (Half) | 4 / 8 | 16 / 32 | 0.00 A (< 10 mA) | < 50 mW | Below 10 A range resolution floor |
| `I100` (Full) | 8 / 8 | 32 (Max) | 0.01 A (10 mA) | 50 mW | Peak load well within StickS3 EXT5V limit |




https://github.com/user-attachments/assets/05f2d372-da91-46a1-a284-ef7cc64dd00e


