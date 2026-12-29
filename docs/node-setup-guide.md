# Wildfire Sentinel — Node Breadboard Setup (Beginner Step-by-Step)

*Goal: get your Feather M0 RFM95 reading both sensors (PM + gas/temp/humidity) on a breadboard and printing the values to your computer. We do it in small, testable steps so nothing is confusing.*

**You'll need:** Feather M0 RFM95, PMSA003I sensor, BME688 sensor, Qwiic-to-male cable + a Qwiic-to-Qwiic cable, breadboard + jumper wires, USB-micro-B **data** cable, soldering iron + solder, and a ~3 inch (78 mm) piece of wire for the antenna.

---

## Part A — Set up the software (do this first, while nothing is plugged in)

1. **Install the Arduino IDE** from arduino.cc (the free desktop app). Open it.
2. **Add Adafruit's board list.** In the IDE menu: **Arduino IDE → Settings** (Windows: File → Preferences). In the box labeled *"Additional Boards Manager URLs,"* paste this and click OK:
   ```
   https://adafruit.github.io/arduino-board-index/package_adafruit_index.json
   ```
3. **Install the board support.** Open **Tools → Board → Boards Manager**. Search and install both:
   - **"Arduino SAMD Boards"**
   - **"Adafruit SAMD Boards"**
4. **Install the sensor libraries.** Open **Tools → Manage Libraries** (Library Manager) and install:
   - **Adafruit PM25 AQI Sensor** (for the PMSA003I)
   - **Adafruit BME680** (this also runs the BME688) — if it asks to install dependencies like *Adafruit Unified Sensor* and *Adafruit BusIO*, click **Install All**.

That's the software ready. Leave the IDE open.

---

## Part B — Assemble the hardware

> ⚠️ **Golden rule: attach the antenna BEFORE you ever power the radio.** Powering the LoRa radio with no antenna can damage it.

5. **Solder the headers onto the Feather.** The board came with loose header strips. Solder them into the two rows of holes so the Feather can plug into a breadboard. (Tip: push the headers into the breadboard first, set the Feather on top, then solder — the breadboard holds everything straight.)
6. **Solder the antenna wire.** Cut a piece of wire **~3 inches (78 mm)** long. Solder one end to the Feather's **antenna pad** (the single small pad next to the radio module — Adafruit's "Feather M0 Radio" guide shows a photo of exactly where). Let the wire stick straight up. That's your bench antenna.
7. **Put the Feather on the breadboard**, straddling the center gap so each pin row is separate.
8. **Wire the first sensor to the Feather.** Your Feather has no Qwiic socket, so use the **Qwiic-to-male-header cable**: plug its Qwiic end into the sensor, and push the 4 loose male pins into the breadboard. Then run jumper wires to connect them to the Feather:

    | Sensor wire | Connects to Feather pin |
    |---|---|
    | Power (red / "VIN" / "3.3") | **3V** |
    | Ground (black / "GND") | **GND** |
    | Data (blue / "SDA") | **SDA** |
    | Clock (yellow / "SCL") | **SCL** |

9. **Add the second sensor by daisy-chaining.** Run a **Qwiic-to-Qwiic** cable from the empty Qwiic port on the first sensor to the second sensor. Both sensors now share the same 4 wires — you don't wire the second one to the Feather separately. (Put the **PMSA003I first**, closest to the Feather, and the BME688 second. Their addresses don't clash, but this order reduced I²C lockups in testing.)

10. **Add decoupling capacitors** across the breadboard's + and − rails, where the sensor power lands: a 0.1 µF ceramic ("104", either way round) and a 100 µF electrolytic (**long leg to +**, striped side to −). See [`../hardware/WIRING.md`](../hardware/WIRING.md) and [`troubleshooting.md`](troubleshooting.md).
10. **Double-check before powering:** 3V (not 5V) to power, GND to GND, SDA to SDA, SCL to SCL, and the antenna wire soldered on.

---

## Part C — Test 1: "Is the board alive?" (Blink)

11. Plug the Feather into your computer with the **USB data cable**.
12. In the IDE: **Tools → Board → Adafruit SAMD → Adafruit Feather M0**. Then **Tools → Port →** pick the port that appears (it may say "Feather M0").
13. Open **File → Examples → 01.Basics → Blink**. Click the **Upload** button (right-arrow).
14. ✅ **Success = the little red LED on the Feather blinks on/off every second.** That means your board, cable, and software all work.

> If upload fails: quickly **double-tap the RESET button** on the Feather (this forces it into upload mode), then click Upload again.

---

## Part D — Test 2: "Do both sensors show up?" (I²C scanner)

This checks your wiring by listing every sensor the Feather can "see."

15. Open a new sketch (**File → New**), delete what's there, and paste this in:

```cpp
#include <Wire.h>
void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);      // wait for the USB serial connection
  Wire.begin();
  Serial.println("Scanning for I2C devices...");
}
void loop() {
  byte count = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("  Found device at 0x");
      Serial.println(addr, HEX);
      count++;
    }
  }
  if (count == 0) Serial.println("  No devices found - check wiring.");
  Serial.println("----");
  delay(3000);
}
```

16. Click **Upload**. When it finishes, open **Tools → Serial Monitor** and set the baud rate (bottom-right dropdown) to **115200**.
17. ✅ **Success = you see two devices:**
    - **0x12** = your PMSA003I (PM sensor)
    - **0x77** = your BME688 (gas/temp/humidity sensor)

> If you see none or only one: unplug, re-check the SDA/SCL wires and that both sensors have power + ground. A swapped SDA/SCL is the #1 beginner mistake.

---

## Part E — Test 3: "Read real values" (both sensors)

18. New sketch, paste this in:

```cpp
#include <Wire.h>
#include "Adafruit_PM25AQI.h"
#include "Adafruit_BME680.h"

Adafruit_PM25AQI aqi = Adafruit_PM25AQI();
Adafruit_BME680 bme;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  Wire.begin();

  if (!aqi.begin_I2C()) { Serial.println("PMSA003I not found - check wiring"); while (1) delay(10); }
  Serial.println("PMSA003I ready");

  if (!bme.begin()) { Serial.println("BME688 not found - check wiring"); while (1) delay(10); }
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);   // heat the gas plate to 320C for 150ms
  Serial.println("BME688 ready");
  Serial.println("----");
}

void loop() {
  PM25_AQI_Data data;
  if (aqi.read(&data)) {
    Serial.print("PM2.5: "); Serial.print(data.pm25_env); Serial.print(" ug/m3   ");
  } else {
    Serial.print("PM read failed   ");
  }

  if (bme.performReading()) {
    Serial.print("Temp: ");     Serial.print(bme.temperature);            Serial.print(" C   ");
    Serial.print("Humidity: "); Serial.print(bme.humidity);               Serial.print(" %   ");
    Serial.print("Gas: ");      Serial.print(bme.gas_resistance / 1000.0); Serial.print(" kOhm");
  } else {
    Serial.print("BME read failed");
  }
  Serial.println();
  delay(2000);
}
```

19. **Upload**, then open the **Serial Monitor** at **115200** baud.
20. ✅ **Success = a new line every 2 seconds** with a PM2.5 number, temperature, humidity, and gas value.
21. **Prove it's really working:** gently breathe near the BME688 — humidity should jump. Wave a little smoke (a blown-out match) near the PMSA003I — PM2.5 should spike. That's your whole sensing front-end alive. 🎉

**Your breadboard node is now complete for Stage 1.** You've hit the "each sensor alone → integrated read" milestones from your prototype plan.

---

## Quick troubleshooting

- **Board won't upload / no port:** double-tap RESET on the Feather, then Upload again. Make sure it's a **data** USB cable.
- **Serial Monitor shows nothing / gibberish:** set baud to **115200** (bottom-right of Serial Monitor).
- **A sensor "not found":** check SDA↔SDA and SCL↔SCL (not swapped), and that both sensors have 3V + GND. Re-run the Test 2 scanner.
- **Gas value looks weird for the first minutes:** normal — the BME688 gas sensor needs to warm up and stabilize.

## Safety reminders
- Antenna soldered on **before** any radio use.
- Power sensors from **3V**, never 5V from an external supply on this bench setup.
- Do the smoke test with a just-blown-out match, over a safe surface — tiny amounts only.

## What's next
Once this works, the next milestones are: (1) set up the Raspberry Pi + RAK2287 **gateway**, then (2) add LoRa **transmit** code to the node so it sends these readings wirelessly to the gateway. Ask me when you're ready and I'll write the radio + gateway steps.
