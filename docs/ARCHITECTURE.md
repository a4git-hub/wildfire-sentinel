# System Architecture

![Architecture](architecture.svg)

```
[Sensor nodes]  ──LoRa 915 MHz──▶  [Home gateway]  ──Wi-Fi/Internet──▶  [Cloud DB]  ──▶  [Dashboard + alerts]
 Feather M0 RFM95                   Pi Zero 2 W +                        time-series        web page
 PMSA003I + BME688                  RAK2287 (SX1302)                     storage            SMS/email (planned)
```

## 1. Sensor node
- Every 60 s it reads the **PMSA003I**: PM1.0, PM2.5, PM10, plus particle counts in 6 size bins (0.3 to 10 µm).
- It also reads the **BME688**: VOC gas resistance, temperature, humidity and pressure.
- It builds one comma-separated packet ([`packet-format.md`](packet-format.md)) and transmits it over LoRa at 915 MHz.
- **Reliability:**
  - A hardware watchdog (8 s) restarts the node if it freezes.
  - An automatic I²C bus recovery runs if the sensors lock up.
  - Readings taken right after boot or recovery are flagged "suspect."
- **Range:** about 1–2 km in hilly terrain, the reason LoRa was picked over Wi-Fi (about 50 m) or cellular (monthly fees and higher power).

## 2. Gateway
- The RAK2287 concentrator listens on 8 channels at once, so many nodes can share one gateway.
- The Raspberry Pi runs the packet forwarder and pushes each packet to the cloud over the home's Wi-Fi.
- It sits indoors, near a window facing the hills.

## 3. Cloud and dashboard
- Packets are stored with a timestamp and node ID.
- The [`../dashboard`](../dashboard) shows live and historical readings per node, battery voltage, and suspect-reading flags.

## 4. Detection logic (in development)
Smoke alone isn't enough, because grills, car exhaust and cooking all raise PM2.5. A fire alarm needs **several signals agreeing**:

| Signal | Wildfire smoke | Grill / cooking | Car exhaust |
|---|---|---|---|
| PM2.5 rise | ✔ sustained | ✔ spiky | small |
| Particle size mix | fine-dominated, broad | depends on source | ultrafine |
| VOC gas resistance drop | ✔ | weaker or none* | ✔ brief |
| Temperature rise + humidity drop | ✔ (fire near) | ✘ | ✘ |
| Duration and spread across nodes | multiple nodes, minutes+ | one node, short | one node, seconds |

\*Early bench observation: cooking pushed PM2.5 to about 320 µg/m³ while gas resistance **did not drop**. That's one data point, not a result.

The research goal is to measure **lead times**: does gas, temperature or humidity move *before* PM2.5? And does fusing the signals cut false alarms? See [`experiment-protocol.md`](experiment-protocol.md).
