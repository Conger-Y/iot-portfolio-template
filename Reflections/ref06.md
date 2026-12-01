## 📝 Session Reflection (`ref06.md`) — Module 06: HUB75 Matrix & Interactive Play

### 📌 Module 06 Summary
In Module 06, we built a complete multi-controller interactive installation across four stages:
1. **32×32 HUB75 Panel Bring-Up (`task1-panel`):** Configured `ESP32-HUB75-MatrixPanel-I2S-DMA` on a 30-pin ESP32 DevKit using direct 3.3 V GPIO drive (without a 74HCT245 level shifter) and verified current limits on a 5 V 4 A power supply.
2. **Two-Controller Breathing Installation (`task2-breathe`):** Linked an M5StickC-S3 sensor node (I2S MEMS microphone + BMI270 IMU) to the ESP32 panel controller over 115200 baud UART (`L <level>` and `H <hue>`), translating claps into breathing speed/brightness and roll tilt into smooth HSV color shifts.
3. **Playable Pocket Instrument (`task3-play`):** Built a standalone **Tilt Theremin** on the M5StickC-S3 where tilting maps continuously to pitch (`220–880 Hz`) and screen hue while `BtnA` gates speaker output.
4. **Repository & Peer Exchange (`Task 4 & 5`):** Cleaned build artifacts (`.pio/`), verified pinout documentation against hardware, and shared demo evidence with our task pod.

---

### 💡 Key Take-Aways & Advice
* **Verify physical pinouts before debugging code:** AI tools accelerate firmware scaffolding, but 90% of hardware bring-up failures come from physical wiring—especially mirrored ribbon cables, 2×4 dual-row headers, and shared ground (`GND`) continuity.
* **Respect boot strapping pins and power sequencing:** Never assign high-frequency data lines to ESP32 strapping pins like `GPIO 12`, and always power the 5 V matrix supply *before* connecting the ESP32 USB cable (and unplug USB *first* when powering down) to prevent back-feeding through GPIO protection diodes.
* **Decouple real-time rendering from sensor polling:** Offloading microphone RMS and IMU math to the M5StickC-S3 kept the ESP32 I2S DMA panel refresh completely jitter-free.

---

### ✅ What Was Good
* **Direct 3.3 V drive worked reliably:** Keeping jumper wires short allowed the 30-pin ESP32 DevKit to drive the 32×32 HUB75 matrix cleanly without a level shifter once the wiring matched.
* **Non-blocking architecture (`millis()`):** Even when unplugging the UART cable between the M5StickC-S3 and ESP32, the panel fell back gracefully to its autonomous breathing cycle instead of freezing.
* **Fast iteration on Task 3:** Reusing the M5Unified IMU and display pipeline made building and testing the Tilt Theremin intuitive and immediately playable within 30 seconds.

---

### 🛠️ What Was Difficult & Common Errors ("Why Isn't It Lighting Up?")
Most of our struggles revolved around recurring hardware and tooling traps during bring-up:

| Symptom / Question | Root Cause | Fix Applied |
| :--- | :--- | :--- |
| **"Code uploaded `[SUCCESS]`, why is the panel completely black?"** | The free end of the 16-pin HUB75 flat ribbon mirrors left/right columns (**View B**), swapping `CLK` and `LAT`; loose `CLK`/`LAT`/`OE` or missing common `GND` also caused blackouts. | Re-mapped ribbon connections using the mirrored **View B** pinout and secured `CLK`, `LAT`, `OE`, and common `GND`. |
| **"ESP32 keeps rebooting / won't flash cleanly"** | `G2` was initially wired to `GPIO 12` (`MTDI`), a boot strapping pin that latches flash voltage on reset. | Reassigned `G2_PIN` to `GPIO 21` in both firmware and wiring. |
| **"Why did the whole panel turn faint red after unplugging 5 V?"** | **Parasitic back-feeding:** 3.3 V signals from the ESP32 leaked through the HUB75 cable into the unpowered panel, lighting only red LEDs (lowest forward voltage, ~1.8 V). | Enforced strict power-on/power-off order (5 V supply first, USB second) to protect ESP32 GPIOs. |
| **"UART connected, why is there no color/sound response?"** | First wired to the white 4-pin Grove port (`G9/G10`) instead of `Serial2` (`G1/G2`), then mis-inserted jumpers into the front row (`G4/G6`) of the 2×4 black HAT2 header. | Re-seated `G1` (back row, next to `GND`) to `D32` and `G2` (front row) to `D33`. |
| **"Why did the ESP32 power LED suddenly turn off?"** | Moving jumpers on the M5 8-pin header accidentally bridged `5V`/`3V3` to `GND`, tripping the PC's USB overcurrent protection. | Isolated peripherals, reset the USB port, and kept `5V`/`3V3` pins unpopulated. |
| **"Git refuses to add `Module06/
