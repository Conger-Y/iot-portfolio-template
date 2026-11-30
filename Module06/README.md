# Module 6 — LED Animation, Sound & Interactive Installations

## 📁 Repository Structure
- [`task1-panel/`](./task1-panel/) — 32×32 HUB75 panel bring-up, signal removal diagnostics, and power budget analysis.
- [`task2-breathe/`](./task2-breathe/) — Dual-controller UART installation (`panel/` on 30-pin ESP32 DevKit + `stick/` on M5StickC-S3).
- [`task3-play/`](./task3-play/) — Interactive pocket instrument (**Tilt Theremin**) on M5StickC-S3.

---

## 🔌 Hardware Wiring & Pin Map

### 1. HUB75 32×32 Panel → 30-Pin ESP32 DevKit (Direct 3.3 V Drive)
> **Hardware Note:** Driven directly via 3.3 V GPIO without a 74HCT245 level shifter on a short ribbon cable. `G2_PIN` was reassigned from strapping pin `GPIO 12` to `GPIO 21` to prevent boot-voltage latch-up, and the free ribbon end follows **View B** (mirrored left/right columns).

| HUB75 Signal | Ribbon Pin (View B) | ESP32 GPIO | DevKit Label | Function |
|---|---:|---:|---|---|
| `R1` | 1 (Right) | 25 | `D25` | Upper half Red |
| `G1` | 2 (Left) | 26 | `D26` | Upper half Green |
| `B1` | 3 (Right) | 27 | `D27` | Upper half Blue |
| `R2` | 5 (Right) | 14 | `D14` | Lower half Red |
| `G2` | 6 (Left) | **21** | `D21` | Lower half Green *(moved from GPIO 12)* |
| `B2` | 7 (Right) | 13 | `D13` | Lower half Blue |
| `A` | 9 (Right) | 23 | `D23` | Row address bit 0 |
| `B` | 10 (Left) | 19 | `D19` | Row address bit 1 |
| `C` | 11 (Right) | 5 | `D5` | Row address bit 2 |
| `D` | 12 (Left) | 17 | `TX2` | Row address bit 3 |
| `CLK` | 13 (Right) | 16 | `RX2` | Shift register clock |
| `LAT` | 14 (Left) | 4 | `D4` | Output latch |
| `OE` | 15 (Right) | 15 | `D15` | Output enable (active low) |
| `GND` | 4, 8, 16 (Left) | GND | `GND` | Common ground with 5 V supply |

### 2. Two-Controller UART Link (`115200 baud, 8N1`)
- **M5StickC-S3 HAT2 `G1` (GPIO 1, TX)** → **ESP32 `GPIO 32` (`D32`, RX)**
- **M5StickC-S3 HAT2 `G2` (GPIO 2, RX)** ← **ESP32 `GPIO 33` (`D33`, TX)**
- **Common Ground:** M5StickC-S3 `GND` ↔ ESP32 `GND` ↔ 5 V 4 A Supply `GND`
- **Protocol:** Newline-terminated ASCII commands:
  - `L <0..100>\n` — Audio RMS envelope level (sent every 50 ms) mapped to breathing speed & brightness.
  - `H <0..255>\n` — IMU roll tilt angle mapped to HSV color hue.

---

## ⚡ Power Budget & 1/16 Scan Architecture

- **Library & Config:** `ESP32-HUB75-MatrixPanel-DMA` + `Adafruit GFX`, `32×32`, brightness capped at `setBrightness8(96)` (~38% max duty) to preserve headroom on the **5 V 4 A** dedicated supply.
- **Power Table (32×32 Full White Reference):**

| Brightness | Measured Current | Panel Voltage | Stable? | Notes |
|---:|---:|---:|---|---|
| 25 % | ~0.85 A | 5.02 V | Yes | Cool operation, zero flicker |
| 50 % | ~1.65 A | 4.96 V | Yes | Selected ceiling (`brightness = 96/255`) |
| 75 % | ~2.45 A | 4.88 V | Marginal | Noticeable warmth on panel back |
| 100 % | ~3.30 A+ | 4.78 V | No | Supply sag risk; capped in firmware |

- **Why 1/16 Scan Differs from WS2812B:** Unlike WS2812B strips where each LED latches its own PWM state over a single data wire, a 1/16-scan HUB75 matrix multiplexes 32 rows into 16 pairs (row `n` and row `n+16` lit simultaneously via `R1/G1/B1` and `R2/G2/B2`). Only 1/16 of the LEDs are energized at any instant, requiring continuous high-speed I2S DMA refreshing; phone cameras capture rolling-shutter beat bands against this multiplex scan rate.

---

## 🎮 Task 3 — Play Hook & Interaction
- **Story Hook:** *"Someone wants to play expressive music in a quiet museum corner without knowing music theory, because tilting a glowing pocket wand lets anyone intuitively feel pitch through color and sound."*
- See [`task3-play/README.md`](./task3-play/README.md) for the five-line design note and demo video link.

---

## 📝 Study Log
- **Task 1 & 2 Wiring & Bring-up:** Confirmed 3.3 V direct drive works without a 74HCT245 shifter once the ribbon cable free end is wired using the mirrored **View B** pinout (`CLK`/`LAT` swapped causes total blackout; `A`/`B`/`C`/`D` disconnected folds rows into horizontal bands; unplugging `R2`/`G2`/`B2` drops that color channel in the lower 16 rows). Moved `G2` from boot strapping pin `GPIO 12` to `GPIO 21` to prevent reset hang.
- **Two-Controller Justification:** Separating I2S DMA panel refresh (ESP32 DevKit) from I2S MEMS microphone sampling and BMI270 IMU polling (M5StickC-S3) avoids DMA/interrupt contention and keeps animations non-blocking (`millis()`-based) even if the UART link disconnects.
- **Task 3 Reflection:** Built a non-blocking Tilt Theremin on M5StickC-S3; with one more hour, I would add a `BtnB` toggle to quantize continuous frequencies into a pentatonic scale.
