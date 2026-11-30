# AGENTS.md - sensor controller (M5StickC-S3)
- Board: M5StickC-S3, `board = esp32-s3-devkitc-1`, `platform = espressif32@6.12.0`, 8 MB partitions, qio_opi, USB CDC; `lib_deps = m5stack/M5Unified`.
- Link: Serial2, HAT2 G1 (TX) / G2 (RX), 115200.
- Protocol: send `L 0..100` every 50 ms; send `H 0..255` when the hue changes.
- Microphone: short blocks, 8 kHz, 256 samples; RMS with a noise floor and AGC.
- Audio is half-duplex: do not use the speaker while recording.
