# Wildfire Sentinel — Technical Design Reference


*Companion to the high-level architecture diagram. Prices are approximate — verify before ordering.*

---

## 1. Connectivity in difficult terrain (hills & valleys, no cell/WiFi)

A node in the hills has no power line and no internet — so it does **not** use cellular or WiFi. It uses **LoRa radio at 915 MHz**, which is built for exactly this problem: very long range (1–3 km line-of-sight), very low power, and — because it's a sub-GHz signal — it diffracts around terrain and through foliage far better than 2.4 GHz (WiFi/Bluetooth).

**The base case (star):** each node broadcasts a tiny packet; the gateway, placed somewhere with a view of the terrain (your house, or a ridge), listens and receives it. No pairing, no maintained connection.

**The hard case (a node in a valley with no line-of-sight):** this is where connectivity "breaks," and there are three fixes, in order of preference:

- **Multi-hop mesh relaying** — the valley node transmits to a nearer node on a ridge, which *relays* the packet onward to the gateway. Adding nodes actually *extends* coverage instead of requiring more gateways. (Meshtastic-style firmware on the same hardware does this.)
- **A dedicated repeater node** — a solar node placed on a high point purely to relay traffic from a dead spot.
- **Gateway/antenna placement** — put the gateway high, use a higher-gain antenna, and orient antennas vertically; elevation solves most line-of-sight problems.

**Store-and-forward (backup):** if a node briefly can't reach anyone, it can buffer readings and send them once a link returns. Fine for trend data; for fire alerts you rely on the mesh so the alert gets out immediately.

> **One-line answer:** LoRa's range plus multi-hop mesh relaying (with smart high-point gateway/repeater placement) gets data out of terrain that has no cellular or WiFi at all.

---

## 2. Surviving temperature extremes

There are two very different cases: **ambient extremes** (cold nights, hot days) the node must run through, and **direct fire heat**, which nothing at this price survives — and shouldn't need to.

### Ambient extremes — handled by component ratings + enclosure design

Most of the electronics already tolerate a wide range:

| Component | Typical operating range | Notes |
|---|---|---|
| MCU (SAMD21 / ESP32) | −40 to +85 °C | Wide industrial-ish range |
| BME688 (gas/temp/RH/pressure) | −40 to +85 °C | Robust |
| LoRa radio (SX127x/SX1262) | −40 to +85 °C | Robust |
| **PM sensor (Plantower)** | **~ −10 to +60 °C** | **Weakest link — narrow range + humidity/condensation sensitive** |
| LiSOCl₂ primary battery | −55 to +85 °C | Excellent — a key reason it was chosen |
| LiFePO₄ rechargeable | Discharge −20 to +60 °C; **charge 0 to +45 °C** | Don't charge below 0 °C |

Enclosure and thermal measures that keep the node inside those ranges:

- **UV-stable weatherproof enclosure** (polycarbonate/ASA, IP66) so sun and rain don't degrade it.
- **Radiation shield / light color** — a dark sealed box in direct sun can hit 70 °C+ internally. A white enclosure or a vented "Stevenson-screen" style shield keeps the electronics near true ambient (which also makes your temperature readings accurate).
- **Vented membrane (Gore vent)** — lets air reach the PM and gas sensors *and* equalizes internal humidity, while blocking liquid water. Add a **desiccant pack** to fight condensation on cold nights.
- **Cold-charge cutoff** — the solar charge controller should stop charging the LiFePO₄ below 0 °C to protect the cell.

### Direct fire heat — designed around, not fought

A ~$65–150 node cannot survive being engulfed in 600–1000 °C flame, and trying to fireproof it would blow the budget. The design philosophy instead:

- **Detect early, then be expendable.** The node's job is to sense the fire's *early* signature and transmit the alert *before* flames reach it. If it's later destroyed, it already did its job.
- **Network redundancy.** Neighboring nodes keep reporting, and the mesh routes around the dead node — the system doesn't go blind.

> **One-line answer:** rated components in a UV-stable, radiation-shielded, vented enclosure (with a cold-charge cutoff) handle everyday extremes; direct fire is handled by transmitting early and relying on redundancy, not by building a fireproof node.

---

## 3. Energy: requirements, power, and sustainability

### Where the power goes (the budget)

A node's battery life is decided almost entirely by **duty cycling** — how often, and for how long, the power-hungry parts run.

| State / part | Rough current | When |
|---|---|---|
| Deep sleep (MCU + radio idle) | ~10–100 µA | Most of the time |
| BME688 + read (gas/temp/RH) | ~1–3 mA | Brief, cheap → can run often |
| **PM sensor fan + laser** | **~100 mA** | **The hog → run briefly & rarely** |
| LoRa transmit | ~120 mA | A few milliseconds per packet |

On a 2,400 mAh cell: at ~1 mA average ≈ 3 months; at ~0.1 mA average ≈ ~2 years. Getting to microamp averages requires deep sleep **and** running the PM fan infrequently.

**Power-smart detection strategy (also on-thesis):** monitor the cheap, low-power sensors (gas, temp, humidity) continuously, and only fire up the expensive PM fan when they flag something suspicious. Since gas is your *early* signal, leaning on it saves power *and* supports your research.

### Two phases of powering the node

- **Phase 1 — primary cell (replace, don't recharge).** Tadiran TL-5903 LiSOCl₂: huge energy density, multi-year shelf life, wide temperature range. When it depletes you swap it. Simplest possible first prototype. (Add a small **pulse capacitor / supercap** so the cell can deliver the brief LoRa transmit spike.)
- **Phase 2 — solar harvesting (sustainable, indefinite).** Panel + rechargeable cell + charge controller: the node runs itself for years. In sunny California hills, even a small panel produces far more energy per day than a low-power node uses.

---

## 4. Low-cost solar + battery-backup options

A practical, low-cost solar upgrade per node (approx. prices — verify):

| Part | Option | ~Price | Purpose |
|---|---|---|---|
| Solar panel | 6 V, 1–2 W mini panel | $6–12 | Daytime power + charging |
| Rechargeable cell | **LiFePO₄** 18650/14500 (recommended) | $6–10 | Storage; safest chemistry, temp-tolerant |
| — or | Li-ion 18650 (cheaper, denser, less heat-tolerant) | $4–8 | Budget alternative |
| Charge controller | Solar LiPo charger (e.g. bq24074 board) | $12–17 | Safe charging from a variable panel |
| — or | CN3065/CN3801 mini solar charger board | $3–6 | Bare-bones budget option |
| Low-power timer | TPL5110 timer breakout | $5 | Cuts MCU power between samples → big battery savings |
| Cell holder | 18650 holder | $2 | — |

**Approx. added cost for the solar upgrade: ~$30–45 per node.** Choose **LiFePO₄** for a device sitting in hot, fire-prone terrain — it's the safest lithium chemistry and tolerates heat/cold and many charge cycles better than Li-ion.

---

## 5. Full component list — Sensor node

| Function | Component | Notes |
|---|---|---|
| Compute + radio | Adafruit Feather M0 RFM95 (900 MHz) — *or* Heltec WiFi LoRa 32 V3 (ESP32) | M0 = best battery life; Heltec = reuse ESP32 skills, cheaper |
| Particulate (smoke) | PMSA003I air-quality sensor (I²C) | PM1.0 / PM2.5 / PM10 |
| Gas + environment | BME688 (VOC gas, temp, humidity, pressure) | The early-warning sensor |
| Antenna | 915 MHz antenna + uFL→SMA pigtail | Radiates the LoRa signal |
| Power (Phase 1) | Tadiran TL-5903 LiSOCl₂ + holder + pulse capacitor | Replaceable primary cell |
| Power (Phase 2) | 6 V solar panel + LiFePO₄ cell + charge controller + TPL5110 timer | Self-sustaining |
| Enclosure | IP66 weatherproof box (UV-stable) | Housing |
| Air access | Gore vented membrane + radiation shield + desiccant | Air in, water out; keeps sensors at ambient |
| Sealing | Cable glands | Weatherproof cable entry |
| Wiring | STEMMA QT / Qwiic I²C cables + header pins | Solderless sensor wiring |
| *(Optional)* Local wind | Small anemometer | Detection logic uses wind; can also come from NOAA/local station |
| *(Optional)* Time/logging | RTC module and/or microSD | Timestamps + local backup |

---

## 6. Full component list — Gateway

| Function | Component | Notes |
|---|---|---|
| Compute | Raspberry Pi Zero 2 W | Runs the packet forwarder |
| LoRa receiver | RAK2287 SX1302 concentrator (SPI, US915) | 8-channel — hears the whole network |
| Adapter | RAK2287 Pi HAT | Mates concentrator to the Pi |
| Antenna | 915 MHz gateway antenna (~3 dBi) + pigtail | Better reception across terrain |
| Storage | microSD card (32 GB) | OS + gateway software |
| Power | 5 V micro-USB supply | 24/7 at home |
| Backhaul | Home WiFi (or Ethernet/cellular if remote) | Internet path to cloud |
| *(If outdoor)* | Weatherproof enclosure + cellular/PoE | Only if not at home |
| Software | Packet forwarder → network server (e.g. ChirpStack / The Things Stack) → database → dashboard | The gateway forwards; the cloud analyzes |

---

## 7. High-level design & data schema

**System layers** (see the architecture diagram):

1. **Edge / nodes** — sense, package, transmit over LoRa; mesh-relay through neighbors.
2. **Gateway** — 8-channel concentrator receives, Pi forwards to the cloud over WiFi.
3. **Cloud / backend** — ingest + time-series store → detection engine → ML layer → alerting.
4. **Presentation** — public dashboard: live map, current readings, risk overlay, alerts.

**Per-reading data packet** (node → gateway → cloud):

```
node_id          # which node
timestamp        # when
pm1_0, pm2_5, pm10   # particulate (smoke)
gas_resistance   # VOC gas (early signal)
temp_c, humidity, pressure
battery_v        # node health telemetry
rssi, snr        # signal quality (added by gateway)
```

**Backend data model (tables):**

- **sites** — deployment locations (lat/lon, CAL FIRE hazard zone, land manager).
- **nodes** — node_id, site, hardware, install date, last-seen, battery status.
- **readings** — time-series of every packet above (the raw data + rolling baselines).
- **events / detections** — when the 3-of-4 rule or an anomaly fires: node, time, which conditions tripped, severity.
- **risk_scores** — per-zone 0–100 score over time (from the XGBoost model + satellite/weather inputs).

**Detection logic:** within any 10-minute window, flag a candidate fire when **≥ 3 of 4** conditions deviate together — PM2.5 rises > X above baseline, temperature climbs > Y/min, humidity falls > Z/min, wind > W. Requiring correlated deviations is what rejects a lone grill or car (multi-sensor fusion = false-alarm filter).

**ML layer:** (1) **anomaly detection** learns "normal" from baseline data and flags coordinated deviations (no fire ground-truth needed); (2) **XGBoost** fuses ground readings + satellite NDVI dryness + weather into an interpretable 0–100 risk score per zone.
