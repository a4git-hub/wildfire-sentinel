# Wildfire Sentinel

**A low-cost, open-source sensor network for early wildfire detection in the wildland-urban interface (WUI).**

Wildfire Sentinel is a network of inexpensive, radio-connected sensor nodes designed to be placed in the fire-prone hills that sit right at the edge of neighborhoods — the wildland-urban interface, where many destructive fires begin. Each node watches for the earliest *chemical* signs of combustion (gas and heat) rather than waiting for visible smoke, and reports to a home gateway over long-range LoRa radio. The goal is not to replace existing wildfire tools, but to add an affordable, hyperlocal early-warning layer that works alongside them.

> Status: **active prototype** (first sensor node under construction). This is a high school research and engineering project; it is experimental and not a certified safety device.

---

## Why this project

Existing wildfire detection tends to be one of three things:

- **Too expensive** — professional camera stations can cost $15,000–50,000 each.
- **Too late** — smoke-based sensors only trigger after a fire has already spread.
- **Too coarse** — satellites lag ~15–30 minutes behind and cover wide areas, not single hillsides.

Wildfire Sentinel targets the gap: **~$65–150 per node**, deployed *in* the terrain where fires start, detecting fires earlier by sensing combustion gases before smoke — and designed to tell a real wildfire apart from everyday sources like backyard grills and passing cars.

## The research question

> In wildland-urban-interface conditions, can a low-cost multi-sensor node detect the chemical signature of early combustion (VOC gas rise, temperature rise, humidity drop) *before* a particulate (PM2.5) smoke sensor — and by how much?

A second question: can multi-sensor fusion reliably distinguish a real fire from common WUI false-alarm sources (grills, vehicles, fireplaces)?

## How it works

```
Sensor nodes  →  LoRa 915 MHz radio  →  Home gateway  →  Cloud  →  Dashboard / alerts
(gas, smoke,       (long range,          (Raspberry Pi +    (store +    (live map,
 temp, humidity)    low power)            concentrator)      analyze)    risk score)
```

- **Sensor node:** Adafruit Feather M0 RFM95 (microcontroller + LoRa radio), PMSA003I particulate sensor (PM1.0/2.5/10), BME688 gas/temperature/humidity/pressure sensor.
- **Gateway:** Raspberry Pi Zero 2 W + RAK2287 LoRa concentrator at home, forwarding data to the cloud over WiFi.
- **Detection logic:** a multi-sensor fusion rule looks for several combustion signatures deviating together, which filters out single-source false alarms.
- **ML layer (planned):** anomaly detection learned from baseline "normal" data, plus an XGBoost risk-scoring model fusing ground readings with satellite vegetation-dryness (NDVI) and weather.

## Repository structure

```
wildfire-sentinel/
├── README.md            # this file
├── BUILD_LOG.md         # dated progress log
├── LICENSE              # open-source license (MIT)
├── firmware/            # Arduino sketches for the sensor node
├── hardware/            # bill of materials, wiring, enclosure notes
├── gateway/             # Raspberry Pi gateway setup
├── docs/                # design docs, architecture, experiment protocols
├── dashboard/           # public dashboard (later)
└── data/                # collected sensor data (later)
```

## Roadmap (high level)

- **Phase 1 — prototype & experiment:** build a single node, run a controlled-burn experiment measuring gas-vs-smoke lead time, deploy 2–3 nodes.
- **Phase 2 — scale & ML:** grow to 8–10 nodes, build the anomaly-detection and risk-scoring models, integrate satellite data.
- **Phase 3 — validate & release:** run through a fire season, publish full open-source documentation so other communities can replicate the system.

## Acknowledgements

Hardware approach reviewed by a UC Berkeley professor specializing in low-power wireless sensor networks. Developed in consultation with the local fire protection district.

## License

Released under the MIT License — see `LICENSE`. The intent is that any community can build and deploy their own network.

---

*Built by a high school student in San Ramon, CA. Questions and collaboration welcome.*
