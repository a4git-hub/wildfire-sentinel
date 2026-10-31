# Build Log — Wildfire Sentinel

A running, dated record of progress, decisions, and problems. Newest entries at the top.
Keep entries short and honest — "what I did, what happened, what's next." This log feeds the eventual methodology write-up and research paper.

---

## 2026-10-10 — First node bring-up (sensors + board)

**Done**
- Installed Arduino IDE, added the Adafruit board package (Adafruit SAMD), selected **Adafruit Feather M0**.
- Uploaded the Blink example successfully — confirmed the board, USB data cable, and toolchain all work (blink rate changed when I edited the delay, proving my code is running).
- Chained the two sensors together (PMSA003I piggybacked to the BME688 via Qwiic).
- Confirmed **power reaches both sensors** — their green power LEDs light up when the wires make contact.

**Problem / learning**
- I²C scanner reported "No devices found." Cause: the Feather's header pins are **not soldered yet**, so the SDA/SCL/power connections are only making loose, intermittent contact. (Blink worked anyway because the onboard LED needs no header pins.)

**Next**
- Solder the Feather headers (with Dad), re-seat sensor wires, re-run the I²C scanner — expecting to see **0x12** (PMSA003I) and **0x77** (BME688).
- Then run the "read both sensors" sketch and confirm live PM / temperature / humidity / gas values.
- Ordered the Raspberry Pi Zero 2 W + RAK2287 gateway parts.

---

## (template for future entries)

## YYYY-MM-DD — short title

**Done**
-

**Problem / learning**
-

**Next**
-
