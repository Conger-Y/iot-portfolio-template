


﻿# Task 3 — Tilt Theremin (Pocket Light & Sound Instrument)

**Story Hook:** Someone wants to play expressive music in a quiet museum corner without knowing music theory, because tilting a glowing pocket wand lets anyone intuitively feel pitch through color and sound.

## Design Note
1. **Input → Output Mapping:** Left/right roll acceleration from the M5StickC-S3 BMI270 IMU maps continuously to screen hue (`0..255`) and audio frequency (`220 Hz` to `880 Hz`), while holding `BtnA` gates the built-in speaker and boosts screen brightness.
2. **Audio Architecture:** Uses output-only tone synthesis gated by `BtnA`, avoiding the ES8311 codec's half-duplex microphone/speaker conflict.
3. **Failure Mode:** Rapid wrist shaking causes abrupt pitch jumps because raw accelerometer values are not low-pass filtered; rapid `BtnA` tapping can also produce faint speaker clicks.
4. **Demo Video:** `./demo-task3.mp4` *(record a 30-second clip tilting the Stick and holding BtnA)*.
5. **Next Step (With One More Hour):** Add a scale-quantizer mode toggled by `BtnB` so players can snap frequencies to a pentatonic scale and never hit a dissonant note.

https://github.com/user-attachments/assets/e95cff11-12c7-49c8-bba5-9fcd7abad024
