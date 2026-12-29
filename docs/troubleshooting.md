# Troubleshooting & Lessons Learned

Real problems from building the first node, and how they were fixed.

## Upload / setup

| Symptom | Cause | Fix |
|---|---|---|
| Upload fails or the board isn't recognized | Wrong board selected (e.g. "Feather M0 Express") | Tools → Board → Adafruit SAMD → **Adafruit Feather M0** (the RFM95 version uses this) |
| Port list shows only `cu.debug-console` / `Bluetooth` | Board not detected, or a charge-only cable | Use a **data** USB cable; double-tap RESET to enter the bootloader |
| Port disappears after plugging into another USB socket | macOS renames it (`usbmodemXXXX`) | Re-select the port in Tools → Port |
| Errors mentioning ESP32 or Bluetooth | An old sketch from another project was open | Close it, open the right `.ino` |
| Red text about `RH_LoRaFileOps` while compiling | RadioHead library warning | Harmless. Ignore it if it says "Done compiling" |

## Sensors not found

| Symptom | Cause | Fix |
|---|---|---|
| I²C scan finds **no devices** | Header pins pushed into the breadboard but **not soldered** | Solder the headers. Friction contact isn't reliable |
| Device appears and disappears | Loose breadboard wire | Reseat the wires and push them in fully |
| Scan shows **0x78** besides 0x12 and 0x77 | Unknown. It's in the reserved I²C range | Appears harmless; firmware doesn't use it |

## I²C bus lockups (the big one)

**Symptom:** after a few minutes both sensors return failures forever, until the board is reset.

**Diagnosis, step by step:**
1. Ran a diagnostic that logs each sensor's failures separately. Both failed at the same moment, which pointed to the **bus**, not a sensor.
2. **Isolation test:** with the BME688 alone, there were **zero failures**. Adding the PMSA003I brought the lockups back. **The PMSA003I jams the bus.** Its fan and laser draw current spikes, and it can hold SDA low mid-transfer.
3. Slowing I²C to **50 kHz** alone didn't fix it.
4. **Chain order:** putting the PMSA003I first (closest to the Feather) stretched the time between lockups to about 140 s.
5. **Decoupling capacitors** (0.1 µF ceramic + 100 µF electrolytic) across the rails cut lockups to roughly one every **2–6 minutes**.

**Firmware fix (v2): automatic recovery**
- `clearBus()`: release the pins, pulse SCL 9 times so any stuck device finishes its byte, then send a STOP condition and restart `Wire` at 50 kHz.
- Re-initialize both sensors, mark the next 3 readings **suspect**, and count the event in `recoveries`.
- Recovery triggers after 2 consecutive "both failed" loops, or 5 consecutive PM failures.
- **Result:** recovery works on the first attempt every time, so data keeps flowing.
- A single PM retry (wait 1.1 s, read again) eliminated isolated PM misses: 41/41 readings were good in testing.

**Planned permanent fix:** let the Feather switch the PMSA003I's power through a MOSFET (power-cycle it if it hangs; this also saves battery), or isolate it behind a TCA9548A I²C multiplexer.

## Readings that look odd

| Observation | Explanation |
|---|---|
| Gas resistance starts around 5 kΩ and climbs to about 50+ kΩ | Normal heater burn-in. Wait 30+ min before trusting it |
| `vbat` ≈ 4.2 V with no battery | The Feather's charger output floats on USB. Ignore it on the bench |
| First readings after a reset jump around | That's why they carry the suspect flag (4) |
| PM2.5 stays high (hundreds of µg/m³) for a long time indoors | Check for cooking or other sources; take the node outside for a clean-air sanity check |

## Power safety
- **Never** connect USB while a non-rechargeable lithium (Tadiran) cell is on the battery port. The onboard charger will try to charge it.
- **Never** transmit without an antenna. The firmware ships with `ENABLE_RADIO 0` until one is attached.
