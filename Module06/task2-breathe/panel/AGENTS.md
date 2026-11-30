# AGENTS.md - panel controller
- Board: MH-ET LIVE ESP32 MiniKit (`mhetesp32minikit`), PlatformIO.
- Panel: 32x32 HUB75, 1/16 scan. Pins: R1=25, G1=26, B1=27, R2=14, G2=21, B2=13, A=23, B=19, C=5, D=17, E=-1, LAT=4, OE=15, CLK=16.
- Power: 5V 4A panel supply, common ground; never from USB or a GPIO.
- Link: Serial2, GPIO32 (RX) / GPIO33 (TX), 115200. Protocol: `L 0..100`, `H 0..255`, newline-terminated.
- Brightness: cap at `setBrightness8(96)` for safe thermal and power margin.
- Keep the loop non-blocking; no `delay()` in the render path.
