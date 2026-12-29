# Wiring

## Sensor node (breadboard prototype)

**Chain order matters:** Feather → **PMSA003I first** → BME688. Putting the power-hungry PMSA003I closest to the Feather reduced I²C lockups noticeably.

```
Feather 3V  ──jumper──▶  breadboard + rail ──▶ PMSA003I VIN ──(Qwiic)──▶ BME688 VIN
Feather GND ──jumper──▶  breadboard − rail ──▶ PMSA003I GND ──(Qwiic)──▶ BME688 GND
Feather SDA ─────────────────────────────────▶ PMSA003I SDA ──(Qwiic)──▶ BME688 SDA
Feather SCL ─────────────────────────────────▶ PMSA003I SCL ──(Qwiic)──▶ BME688 SCL
```

| Net | From | To | Wire color |
|---|---|---|---|
| 3V3 | Feather **3V** | + rail → PMSA003I VIN → BME688 VIN | red |
| GND | Feather **GND** | − rail → PMSA003I GND → BME688 GND | black |
| SDA | Feather **SDA** | PMSA003I SDA → BME688 SDA | blue |
| SCL | Feather **SCL** | PMSA003I SCL → BME688 SCL | yellow |
| RF | Feather **ANT** pad | 78 mm wire (bench), or uFL→SMA pigtail → antenna | — |

**Built into the Feather, nothing to wire:** the SAMD21 talks to the RFM95 radio over SPI (CS = D8, IRQ = D3, RST = D4), and A7 reads BAT ÷ 2 for battery monitoring.

### Step by step

1. The Feather M0 RFM95 has **no Qwiic socket**, so use a **Qwiic → male-header** cable from the PMSA003I into the breadboard.
2. Plug the red and black pins into the breadboard's **+ and − rails**, then run jumpers from the Feather's **3V** column to the + rail and from its **GND** column to the − rail. (On the Feather, the AREF pin sits between 3V and GND. Don't wire AREF.)
3. Plug the blue and yellow pins into the Feather's **SDA** and **SCL** columns.
4. Daisy-chain the BME688 from the PMSA003I's second Qwiic port.
5. **Decoupling capacitors** across the + and − rails, right where the sensor cable lands:
   - 0.1 µF ceramic ("104"): either orientation.
   - 100 µF electrolytic: **long leg (+) to the + rail, striped leg (−) to the − rail.**
6. **Antenna:** solder a 78 mm solid-core wire into the ANT pad. Keep it straight. **Never transmit without an antenna attached.**

Use the 3.3 V **3V** pin for the sensors, not USB 5 V. The PMSA003I breakout makes its own 5 V for its fan.

### I²C addresses

| Device | Address |
|---|---|
| PMSA003I | 0x12 (fixed) |
| BME688 | 0x77 |

An unexplained extra address, **0x78**, also appears in scans. It sits in the reserved I²C range and so far appears harmless.

## Power rules

- **Bench:** USB power only, no battery attached.
- **Field:** battery only, no USB. The Feather's onboard charger feeds its battery port whenever USB is connected, and a **Tadiran LiSOCl₂ cell must never be charged**.
- **Field power path:**
  - Tadiran (+) → **Schottky diode** → Feather battery port.
  - A **supercap** across battery port and GND supplies the LoRa transmit spike.
  - The diode drops about 0.3 V. All parts still operate, but LoRa maximum power may drop slightly; verify with a multimeter.
- **Phase 2:** solar needs a LiFePO₄-specific charger. The Feather's built-in charger is for LiPo only.

## Gateway

The RAK2287 Pi HAT plugs straight onto the Pi's 40-pin header, so there are no loose wires.

| Pi pin | Signal | Used for |
|---|---|---|
| 1 | 3V3 | Logic reference |
| 2, 4 | 5 V | Powers the HAT + concentrator |
| 6 (+ others) | GND | Ground |
| 19 | GPIO10 MOSI | SPI0 data → SX1302 |
| 21 | GPIO9 MISO | SPI0 data ← SX1302 |
| 23 | GPIO11 SCLK | SPI0 clock |
| 24 | GPIO8 CE0 | SPI chip select |
| 11 | GPIO17 | SX1302 reset (RAK default; confirm in RAK's documentation) |
| 8, 10 | UART | GPS (unused) |

Gateway setup notes:
- Enable SPI in `raspi-config`.
- Attach the antenna before powering up.
- Use a 5 V 2.5 A supply.
- Support the HAT's overhang with standoffs.
