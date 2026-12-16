
# Reflection — Module 08: Hardware Verification & Empirical Measurements (Task C)

## What was difficult, where did you struggle?

The biggest challenges during Task C came from physical hardware debugging rather than writing the firmware itself—specifically **USB-CDC serial port instability** and **multimeter circuit diagnostics** while measuring the WS2812B LED strip on the M5StickS3:

1. **Dynamic COM Port Re-enumeration & Brownout Boot Loops:**
   When wiring the external WS2812B strip in series with the multimeter on the `EXT5V` rail, initial circuit resistance/load dips triggered the M5StickS3 power-management brownout protection. The board repeatedly rebooted between the startup screen and `safe` mode, causing Windows to disconnect and re-enumerate the USB-CDC port dynamically (shifting from `COM11` to `COM13`) and breaking my automated PowerShell serial test scripts.
2. **Diagnosing a Blown Multimeter `mA` Fuse:**
   After confirming the `10 A` range worked (`0.01 A` peak at full brightness `I100`), I switched the red probe to the `mA` jack to get higher resolution for `I0` and `I50`. Suddenly, the LED strip stopped lighting up completely even though the StickS3 screen showed `active` and the multimeter display still showed `000`. Because the multimeter screen runs on its own internal battery, it took systematic isolation (bypassing the multimeter to connect `EXT5V` directly to the strip) to realize the internal `mA` fast-blow fuse had opened, turning the meter into an open circuit on the 5 V power rail.

---

## What is your take-away, what do you want to remember, what would be your advice?

* **Isolate Power from Measurement Before Debugging Firmware:** Whenever an external actuator (like an LED strip) fails to respond while the microcontroller appears active, immediately test the power rail with a direct bypass wire. Never assume a multimeter reading `000` means zero current—on standard digital multimeters, a blown `mA` fuse creates an open circuit while the screen stays powered by its internal battery.
* **Always Verify Active COM Ports & DTR Flags on ESP32-S3:** Native USB-CDC on ESP32-S3 boards re-enumerates whenever power drops. Always check active ports (`pio device list`) right before opening a serial connection and explicitly assert `DtrEnable = $true` in host scripts.
* **Document Instrument Resolution Limits Honestly:** When a `10 A` range only resolves down to `0.01 A` (`10 mA`), recording `0.00 A (< 10 mA)` for low-load states (`I0`, `I50`) alongside the instrument's resolution floor is much better engineering practice than guessing numbers or risking hardware damage.
