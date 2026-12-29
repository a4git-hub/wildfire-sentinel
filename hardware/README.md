# Hardware

Everything needed to build a Wildfire Sentinel **sensor node** and the **home gateway**.

| File | What's in it |
|---|---|
| [`BOM.md`](BOM.md) | Parts list with prices, for the node, the gateway, and the later field build |
| [`BOM.xlsx`](BOM.xlsx) | Same BOM as an editable spreadsheet |
| [`WIRING.md`](WIRING.md) | Exact connections, breadboard layout, power rules |
| [`schematics/node_schematic.svg`](schematics/node_schematic.svg) | Node wiring schematic |
| [`schematics/gateway_schematic.svg`](schematics/gateway_schematic.svg) | Gateway wiring schematic |

## Sensor node (current prototype)

![Node schematic](schematics/node_schematic.svg)

| Part | Role |
|---|---|
| Adafruit Feather M0 RFM95 LoRa 900 MHz (#3178) | Microcontroller + LoRa 915 MHz radio |
| Adafruit PMSA003I (#4632), I²C 0x12 | Particulate sensor: PM1.0 / PM2.5 / PM10 + 6 particle-size bins |
| Adafruit BME688 (#5046), I²C 0x77 | VOC gas, temperature, humidity, pressure |
| STEMMA QT / Qwiic cables | I²C wiring (red 3.3 V, black GND, blue SDA, yellow SCL) |
| 0.1 µF ceramic + 100 µF electrolytic capacitors | Decoupling across 3.3 V / GND (reduces I²C lockups) |
| 78 mm wire on the ANT pad | Bench antenna (quarter-wave for 915 MHz) |

**Status:** working on a breadboard, powered over USB. Both sensors read live data; the firmware ([`../firmware`](../firmware)) recovers automatically from occasional I²C lockups.

## Home gateway (ordered, not built yet)

![Gateway schematic](schematics/gateway_schematic.svg)

| Part | Role |
|---|---|
| Raspberry Pi Zero 2 WH (pre-soldered header) | Runs the packet forwarder; sends data to the cloud over Wi-Fi |
| RAK2287 SX1302 concentrator (SPI, US915) | 8-channel LoRa receiver that hears every node |
| RAK2287 Pi HAT | Connects the concentrator to the Pi's 40-pin header |
| 915 MHz antenna + uFL→SMA pigtail | Reception (upgrade to a 3–6 dBi antenna for range tests) |
| microSD 32 GB, 5 V 2.5 A supply | OS + power |

## Field build (planned, Phase 2)

The deployed node adds:
- a weatherproof IP66 enclosure with vented membranes (air in, water out);
- a radiation shield, so sunlight doesn't skew temperature readings;
- a cable gland;
- battery power: a Tadiran TL-5903 primary cell, Schottky diode and supercap, later solar + LiFePO₄;
- a uFL connector so the antenna can sit outside the box.

See [`BOM.md`](BOM.md) and [`../docs/technical-design.md`](../docs/technical-design.md).

> ⚠ **Safety:** never connect USB while a non-rechargeable lithium cell is attached to the Feather's battery port. The onboard charger would try to charge it. See [`WIRING.md`](WIRING.md).
