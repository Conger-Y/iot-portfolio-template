# Module 6 — LED Animation, Sound & Interactive Installations
 ## 🎯 Learning Goals

Through designing, debugging, and documenting this module, we achieved four core engineering objectives:

1. **Multiplexed Matrix Driving & Low-Level Hardware Debugging (`Task 1`)**
   * Mastered the architectural differences between **1/16-scan HUB75 LED matrices** (continuous high-speed I2S DMA scanning) and single-wire addressable strips like WS2812B (latched per-pixel PWM).
   * Verified physical pinouts against mirrored flat-ribbon layouts (**View B**), avoided boot-strapping pin conflicts by reassigning `G2` from `GPIO 12` to `GPIO 21`, enforced brightness ceilings (`setBrightness8(96)`) within the 5 V 4 A power budget, and followed strict power-up/down sequencing to prevent GPIO parasitic back-feeding.

2. **Decoupled Two-Controller Architecture & Non-Blocking Communication (`Task 2`)**
   * Separated real-time I2S DMA display rendering (30-pin ESP32 DevKit) from sensor sampling (I2S MEMS microphone and BMI270 IMU on the M5StickC-S3) to eliminate interrupt and DMA contention.
   * Implemented a lightweight, newline-terminated ASCII UART protocol (`115200 baud`, `L <level>` and `H <hue>`) paired with a non-blocking `millis()` render loop that degrades gracefully to an autonomous breathing cycle if the serial link disconnects.

3. **Multimodal Mapping & User-Centered Interaction Design (`Task 3`)**
   * Translated continuous physical inputs (roll tilt angle and button gating) into synchronized visual (HSV color/brightness) and auditory (frequency synthesis) feedback.
   * Engineered around hardware constraints—using `BtnA` to gate speaker output and avoid the ES8311 codec's half-duplex mic/speaker conflict—while framing the **Tilt Theremin** with a clear **Story Hook** for zero-instruction playability.

4. **Reproducible Documentation & Collaborative Reflection (`Task 4 & 5`)**
   * Maintained repository hygiene by excluding build artifacts (`.pio/`) via `.gitignore` and keeping pinout tables, current measurements, and firmware implementations strictly synchronized.
   * Evaluated real-world installation constraints (thermal dissipation, strain relief, fault tolerance) and consolidated debugging insights (`ref06.md`) through structured pod peer review.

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
<img width="1280" height="2275" alt="4777193291873798a701e1aa5ffef131" src="https://github.com/user-attachments/assets/4373d752-249f-4dec-935e-fb6452e75ce9" />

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

 ### 25 %
 <img width="1080" height="1919" alt="e0e1bbaf768b0910bab1852ab65c6250" src="https://github.com/user-attachments/assets/6327f42b-0c85-46c1-ab20-f92d24b93b35" />
 ### 50 %
 <img width="1080" height="1919" alt="b7751a6942a575011092faf74791e1e3" src="https://github.com/user-attachments/assets/0478ff6a-34d4-465b-9dc3-f304384733c6" />

 ### 75 %
<img width="1080" height="1919" alt="3b5cec463216f2eea83f52e1943619be" src="https://github.com/user-attachments/assets/4e5703dd-7373-4ce1-969c-d742736b82d8" />

 ### 100 %
 <img width="1080" height="1919" alt="c62a91d90cbfb34c8bf3a4957100126f" src="https://github.com/user-attachments/assets/a9b98c1e-5fdd-493b-abdf-31d06ab28f55" />

---
##  Task 2 — 

https://github.com/user-attachments/assets/18cca1c7-530c-4776-83a0-22f05bdbb7e6







---
## 🎮 Task 3 — Play Hook & Interaction
- **Story Hook:** *"Someone wants to play expressive music in a quiet museum corner without knowing music theory, because tilting a glowing pocket wand lets anyone intuitively feel pitch through color and sound."*
- See [`task3-play/README.md`](./task3-play/README.md) for the five-line design note and demo video link.


---

## 📝 Study Log
- **Task 1 & 2 Wiring & Bring-up:** Confirmed 3.3 V direct drive works without a 74HCT245 shifter once the ribbon cable free end is wired using the mirrored **View B** pinout (`CLK`/`LAT` swapped causes total blackout; `A`/`B`/`C`/`D` disconnected folds rows into horizontal bands; unplugging `R2`/`G2`/`B2` drops that color channel in the lower 16 rows). Moved `G2` from boot strapping pin `GPIO 12` to `GPIO 21` to prevent reset hang.
- **Two-Controller Justification:** Separating I2S DMA panel refresh (ESP32 DevKit) from I2S MEMS microphone sampling and BMI270 IMU polling (M5StickC-S3) avoids DMA/interrupt contention and keeps animations non-blocking (`millis()`-based) even if the UART link disconnects.
- **Task 3 Reflection:** Built a non-blocking Tilt Theremin on M5StickC-S3; with one more hour, I would add a `BtnB` toggle to quantize continuous frequencies into a pentatonic scale.

---

## 🏗️ Installation Constraints (Heat, Mounting & Fault Tolerance)
- **Thermal & Power Margin:** Full-white duty draws >3.3 A and heats the rear PCB rapidly; capping firmware luminance at `setBrightness8(96)` (~38%) keeps current below 1.7 A with stable 5 V rail headroom and minimal heat buildup.
- **Physical Mounting & Diffuser:** Rigid frame mounting with strain relief on both the 16-pin HUB75 ribbon and thick 5 V power leads prevents intermittent `CLK`/`LAT` blackouts; a front acrylic diffuser blends individual 5 mm pitch LEDs into a continuous glow.
- **Graceful Degradation (Fault Handling):** Because rendering runs on a non-blocking `millis()` loop, if the UART link drops or the M5StickC-S3 sensor node disconnects, the ESP32 panel controller falls back seamlessly to its autonomous ambient breathing cycle without freezing.

---

## 🤝 Agreed Learning (Pod Discussion)
1. **Ribbon Orientation Matters Most:** The free end of a HUB75 flat cable mirrors pin pairs left-to-right (**View B**); swapping `CLK` and `LAT` results in a completely dark panel even when firmware runs cleanly.
2. **Avoid Boot Strapping Pins for Data:** Using `GPIO 12` (`MTDI`) for `G2` risks brownout/boot loops on reset; reassigning `G2` to a safe GPIO (`GPIO 21` / `GPIO 18`) eliminates random upload and boot failures.
3. **Two-Controller Separation Pays Off:** Offloading I2S MEMS audio RMS calculation and BMI270 IMU polling to the M5StickC-S3 keeps the ESP32 I2S DMA matrix refresh completely jitter-free.
4. **Half-Duplex Audio Constraint:** On the M5StickC-S3 (ES8311 codec), microphone recording and speaker output cannot run simultaneously—interactive instruments must gate audio output (e.g., via `BtnA`) or use an external output device.
5. **Core Joint Takeaway:** *Hardware pinout verification and power budgeting must happen before writing animation logic—AI scaffolding accelerates code structure, but physical signal and ground integrity decide whether first light succeeds.*
