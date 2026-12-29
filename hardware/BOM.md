# Bill of Materials

Prices are approximate list prices (USD, late 2026). Verify them before ordering.

## Sensor node — bench prototype (≈ $115)

| Part | Qty | ~Price | Notes |
|---|---|---|---|
| Adafruit Feather M0 RFM95 LoRa — **900 MHz** (#3178) | 1 | $34.95 | Not the M0 Express or M4 (those have no radio) |
| Adafruit PMSA003I Air Quality Breakout (#4632) | 1 | $44.95 | I²C version, onboard 5 V boost (runs from 3.3 V) |
| Adafruit BME688 STEMMA QT (#5046) | 1 | $22.50 | Drop-in upgrade from the BME680 |
| STEMMA QT / Qwiic cables (incl. one Qwiic → male header) | 2–3 | ~$3 | The Feather M0 RFM95 has no Qwiic port |
| 915 MHz antenna + uFL→SMA pigtail | 1 | ~$10 | Bench option: 78 mm solid-core wire on the ANT pad |
| 0.1 µF ceramic ("104") + 100 µF electrolytic capacitor | 1 each | <$1 | Decoupling on the 3.3 V rail |
| Breadboard, jumper wires, USB micro-B **data** cable | — | ~$14 | Charge-only cables won't program the board |

## Home gateway (≈ $140–155, one-time, shared by all nodes)

| Part | Qty | ~Price | Notes |
|---|---|---|---|
| Raspberry Pi Zero 2 **WH** | 1 | ~$18 | "WH" = header pre-soldered |
| RAK2287 concentrator — **SPI, US915** | 1 | $84 | GPS version not required |
| RAK2287 Pi HAT | 1 | $19 | |
| microSD card, 32 GB | 1 | ~$8 | |
| 5 V **2.5 A** micro-USB supply | 1 | ~$8 | Weak supplies cause resets |
| 915 MHz gateway antenna (3–6 dBi) + pigtail | 1 | ~$18 | Optional at first: a spare stubby antenna works for bench tests |
| USB-C SD card reader | 1 | ~$10 | Only if your computer has no SD slot |
| M2.5 standoffs | 1 kit | ~$6 | Optional: supports the HAT overhang |

## Field build additions (later, ≈ $35–75 per node)

| Part | ~Price | Why |
|---|---|---|
| Tadiran TL-5903 LiSOCl₂ AA, 3.6 V, 2.4 Ah | ~$9 | Multi-year primary cell (replace, never recharge) |
| **1×AA** holder + JST-PH 2-pin cable | ~$3 | Connects the cell to the Feather's battery port |
| Schottky diode (1N5817) | <$1 | Blocks the onboard charger from charging the primary cell |
| Supercap ~0.22 F, 5.5 V | ~$3 | Supplies the LoRa transmit current spike (100 µF is too small) |
| uFL SMT connector (Adafruit #1661) | ~$1 | Most Feather M0 RFM95 boards ship without one |
| IP66 enclosure (e.g. Hammond 1554) | ~$15 | |
| Vented membranes ×2, cable gland, radiation shield | ~$10 | Air reaches the sensors; water and sun don't |
| Perfboard or FeatherWing proto | ~$5 | Soldered build (breadboards are unreliable outdoors) |
| *Phase 2:* 6 V 1–2 W solar panel + LiFePO₄ cell + **LiFePO₄-specific** charger + TPL5110 timer | ~$30–45 | Self-sustaining power |

## Cost summary

| | Cost |
|---|---|
| Node electronics | ≈ $115 |
| Field-ready node | ≈ $150 |
| Gateway (one-time) | ≈ $155 |
| 3-node pilot + gateway | ≈ $600 |

Compare with $15,000–50,000 for a professional wildfire camera station.
