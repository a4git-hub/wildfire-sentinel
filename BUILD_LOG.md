# Build Log — Wildfire Sentinel
 
A dated record of progress, decisions and problems. Newest entries at the top.
Dates marked "~" are approximate (reconstructed from notes). This log feeds the methodology write-up and research paper.
 
---
 
## Next up
 
- [ ] Add decoupling capacitors (0.1 µF ceramic "104" + 100 µF electrolytic, stripe to GND) across 3V/GND where the sensor cable lands.
- [ ] Run firmware v2 with `ENABLE_RADIO 0` and `SEND_INTERVAL 5000UL`, then count bus recoveries over about 15 minutes, with and without the capacitors.
- [ ] Solder the antenna (78 mm wire on the ANT pad, or a uFL connector), then set `ENABLE_RADIO 1` and confirm `LoRa: OK`.
- [ ] Order and build the gateway (Raspberry Pi Zero 2 W + RAK2287 Pi HAT); receive the first packet over LoRa.
- [ ] Return the wrong board (Feather M4 Express); get a 1×AA holder and a Schottky diode for field power.
- [ ] Update the MIT THINK proposal with real progress (due **Jan 1, 2027**).
 
---
 
## 2026-12-23 — Bus lockup diagnosed; firmware v2
 
**Done**
- Isolation test: with the PMSA003I unplugged, the BME688 ran for several minutes with **zero** failures. With both connected, the I²C bus locked up repeatedly. **Conclusion: the PMSA003I causes the lockups.** Its green power LEDs stayed on throughout, so power reaches the sensors; it is a bus/noise problem, not a dead sensor.
- Tried slowing I²C to 50 kHz: lockups continued, so bus speed is not the main cause.
- **Swapped the daisy-chain order** (Feather → PMSA003I → BME688, giving the PMSA003I the shortest power path). Stable run time improved from about 10–40 s to about 140 s between lockups. This suggests power dips from the PMSA003I's fan are a factor.
- Auto-recovery (9 clock pulses + re-initializing the sensors) works: lockups now clear on the first attempt.
- Wrote **firmware v2** (`wildfire_node.ino`):
  - 50 kHz I²C
  - automatic bus recovery, with a 1 s wake-up delay
  - no empty packets when both sensors fail
  - a `flags` field marking suspect readings
  - all six particle size bins
  - a watchdog timer
  - an `ENABLE_RADIO` switch for testing before the antenna is attached
- Updated the dashboard parser to match the v2 packet format.
- Found 0.1 µF and 100 µF capacitors at home to try as a noise fix.
 
**Observations**
- **Real-world false-alarm case:** cooking in the kitchen next door pushed PM2.5 to about **320–330 µg/m³** (about 12× the room's normal level) while BME688 gas resistance **did not drop** (it stayed around 48–57 kΩ, still rising from warm-up). One informal observation, not data. It is exactly the grill/cooking-vs-wildfire distinction the project targets.
- After each recovery, temperature jumps about 1 °C and gas jumps briefly (a side effect of re-initializing the BME688). These readings are now flagged so they can be excluded from analysis.
- BME688 gas resistance settled at about **55 kΩ** after warm-up (it started at 5.7 kΩ).
 
---
 
## 2026-12-22 — Headers soldered; first live sensor data
 
**Done**
- Soldered the Feather M0 headers.
- Fixed the IDE setup: closed an old ESP32 sketch, changed the board from "Feather M0 *Express*" to **Adafruit Feather M0**, selected the correct `cu.usbmodem` port, and set the baud rate to 115200.
- I²C scan found **0x12 (PMSA003I)** and **0x77 (BME688)**, plus an unexplained **0x78** in the reserved address range (probably harmless).
- **First live readings:** PM2.5 ≈ 31 µg/m³, temperature ≈ 18.8 °C, RH ≈ 52%, pressure ≈ 1001.7 hPa, gas warming up from 5.7 kΩ. The particle counts were consistent (mostly fine particles, zero above 2.5 µm).
- Built two artifacts: a **3D model** of the node and gateway at real part dimensions, and **wiring schematics** with netlists.
 
**Problems / learning**
- Both sensors began failing together after a few readings, so I started diagnosing a shared-bus problem (continued 12-23).
- Moving the USB cable to a different socket changed the port name (`usbmodem1101` → `usbmodem21101`), which made uploads fail until the port was re-selected.
- **Safety finding:** the Feather's onboard charger feeds the BAT pin whenever USB is connected, and the Tadiran cell is **not rechargeable**. Rule: bench = USB only, field = battery only. Add a Schottky diode as backup protection.
 
---
 
## ~2026-12-19 to 12-20 — MIT THINK prep
 
- Drafted the MIT THINK abstract (about 215 words) and answered the proposal questions. THINK funds proposals (up to $1,000); deadline Jan 1, 2027.
- Confirmed per-node cost: about **$115** for the electronics, about **$150** field-ready, plus a one-time gateway cost of about $155.
- Wrote a full project brief for reference.
 
## ~2026-12-05 — Data and abstract decisions
 
- Decided to log all six PMSA003I particle-size bins. Combustion smoke is mostly very fine particles, while dust and pollen are coarser, which may help reject false alarms.
 
## 2026-10-31 — Software while waiting to solder
 
- Wrote node firmware v1 (sensor read → CSV packet → LoRa) and a dashboard prototype running on simulated data.
 
## 2026-10-10 — Documentation
 
- Created the GitHub repo: `README.md`, `BUILD_LOG.md`, folders (`firmware/`, `hardware/`, `gateway/`, `docs/`, `dashboard/`, `data/`), MIT license.
- Wrote a private context brief (not committed publicly, since it names contacts).
 
## 2026-10-03 — First bring-up
 
- Installed the Arduino IDE and the Adafruit SAMD board package.
- **Blink uploaded successfully**: changing the delay changed the blink rate, proving code upload works.
- Chained the sensors via Qwiic; the green power LEDs lit.
- I²C scan reported "No devices found." Cause: the headers were not soldered yet (Blink works without headers because the LED is on the board).
 
## ~2026-09-17 to 09-19 — Parts arrived
 
- Correct: Feather M0 RFM95 (#3178), PMSA003I (#4632), BME688 (#5046), Qwiic cables (#4210 ×5 + an Amazon kit), uFL→SMA pigtails with 915 MHz stubby antennas, Tadiran battery.
- Problems:
  - **Wrong board:** a Feather **M4 Express** (no radio), to be returned.
  - **Wrong battery holder:** 2×AA instead of the 1×AA a single cell needs.
  - **Extras not on the BOM:** PowerBoost 500 and a LiPo charger.
 
## ~September 2026 — Planning, outreach, ordering
 
- **Project reframed** from "build a detector" to a research question: does gas rise before smoke in the WUI, and can multi-sensor fusion reject false alarms? Two-track plan: bench experiments on our own property, field deployment only with permission.
- Researched prior work and competition strategy (ISEF via CCCSEF; Regeneron STS in senior year).
- **Deployment land identified:** the hills at our street ends are private property of the **Canyon Crest of Canyon Lakes Country Club HOA** (managed by FirstService Residential). Written permission is needed before placing any equipment.
- Emailed SRVFPD (Fire Chief Jonas Aguiar), who routed it to **Brian Olson**. Built a 4-slide deck and **met with Brian**: positive response, he is open to future questions, and he framed the solution as a mix of existing and new tools.
- Built the BOM and order checklist; ordered the node parts (DigiKey order shipped Sep 14).
 
## Before June 2026
 
- Prof. Kris Pister (UC Berkeley) reviewed the hardware approach and recommended LoRa and the Tadiran LiSOCl₂ battery.
- Prior projects: BreatheBand (wearable air-quality monitor), AirSense (2nd place, CCCSEF).
 
