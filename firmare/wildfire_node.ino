/*
  Wildfire Sentinel - Sensor Node Firmware  (v2, Dec 23 2026)
  --------------------------------------------------------------
  Board : Adafruit Feather M0 RFM95 (900 MHz)   [Tools > Board > Adafruit SAMD > Adafruit Feather M0]
  Sensors (I2C): PMSA003I (0x12, particulate), BME688 (0x77, gas/temp/humidity/pressure)
  Radio : LoRa 915 MHz (US) via RadioHead RH_RF95

  New in v2:
    - I2C bus slowed to 50 kHz (more noise-tolerant)
    - Automatic I2C bus recovery: if both sensors fail twice in a row (or the PM sensor
      fails 5 times in a row), the bus is cleared (9 clock pulses + STOP) and the sensors
      are re-initialized. No human needs to press RESET.
    - No empty packets: a cycle where both sensors fail is retried after 2 s instead of sent.
    - "flags" field marks suspect readings (sensor failed, or taken right after a recovery,
      when temperature/gas briefly jump). Drop flagged readings during analysis.
    - All six PMSA003I particle-size bins are logged.
    - Watchdog timer: if the program ever freezes completely, the Feather restarts itself.
    - ENABLE_RADIO switch so you can test everything BEFORE the antenna is attached.

  Packet format (comma-separated, one line):
    WS,nodeId,seq,uptime_s,pm1,pm25,pm10,n03,n05,n10,n25,n50,n100,gas_kohm,temp_c,humidity,pressure_hpa,vbat,flags,recoveries
      n03..n100 = particles per 0.1 L larger than 0.3 / 0.5 / 1.0 / 2.5 / 5.0 / 10 um
      flags (add together): 1 = PM read failed, 2 = BME read failed, 4 = within 3 readings of a bus recovery
      recoveries = total bus recoveries since power-on

  Libraries (Tools > Manage Libraries):
    Adafruit PM25 AQI Sensor, Adafruit BME680, RadioHead (Mike McCauley), Adafruit SleepyDog
*/

#include <Wire.h>
#include <SPI.h>
#include <RH_RF95.h>
#include <Adafruit_SleepyDog.h>
#include "Adafruit_PM25AQI.h"
#include "Adafruit_BME680.h"

// ---------------- CONFIG ----------------
#define NODE_ID        1
#define SEND_INTERVAL  60000UL   // ms between readings. Use 5000UL for bench testing.
#define ENABLE_RADIO   0         // 0 = don't transmit (no antenna yet). Set to 1 ONLY after the antenna is attached.
#define RF95_FREQ      915.0     // US 915 MHz band
#define I2C_CLOCK      50000     // 50 kHz

#define RFM95_CS   8             // Feather M0 RFM95 radio pins (fixed by the board)
#define RFM95_INT  3
#define RFM95_RST  4
#define VBATPIN    A7            // battery monitor (reads BAT / 2)

#define F_PM_FAIL    1
#define F_BME_FAIL   2
#define F_RECOVERED  4
#define SUSPECT_READINGS_AFTER_RECOVERY 3
// ----------------------------------------

RH_RF95 rf95(RFM95_CS, RFM95_INT);
Adafruit_PM25AQI aqi = Adafruit_PM25AQI();
Adafruit_BME680  bme;

bool     radioOK = false;
uint32_t seq = 0, recoveries = 0;
uint8_t  bothFailStreak = 0, pmFailStreak = 0, suspectLeft = 0;

// Wait without letting the watchdog bite
void waitMs(uint32_t ms) {
  uint32_t t0 = millis();
  while (millis() - t0 < ms) { Watchdog.reset(); delay(50); }
}

void setupBME() {
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);           // gas plate 320 C for 150 ms
}

void initSensors() {
  bool a = aqi.begin_I2C();
  bool b = bme.begin();
  if (b) setupBME();
  Serial.print(F("  PMSA003I: ")); Serial.print(a ? F("OK") : F("not responding yet"));
  Serial.print(F("   BME688: "));  Serial.println(b ? F("OK") : F("not responding"));
}

// Open-drain style line control: drive LOW, or release (pull-up resistors make it HIGH)
static void lineLow(int pin)     { pinMode(pin, OUTPUT); digitalWrite(pin, LOW); }
static void lineRelease(int pin) { pinMode(pin, INPUT); }

// Free a sensor that is holding SDA low: 9 clock pulses, then a STOP condition
void clearBus() {
  Wire.end();
  lineRelease(PIN_WIRE_SDA);
  for (int i = 0; i < 9; i++) {
    lineLow(PIN_WIRE_SCL);     delayMicroseconds(10);
    lineRelease(PIN_WIRE_SCL); delayMicroseconds(10);
  }
  lineLow(PIN_WIRE_SDA);       delayMicroseconds(10);   // STOP: SDA low -> high while SCL high
  lineRelease(PIN_WIRE_SCL);   delayMicroseconds(10);
  lineRelease(PIN_WIRE_SDA);   delayMicroseconds(10);
  Wire.begin();
  Wire.setClock(I2C_CLOCK);
}

void recoverBus() {
  recoveries++;
  Serial.print(F(">> I2C bus stuck - recovery #")); Serial.println(recoveries);
  clearBus();
  waitMs(1000);                         // give the PMSA003I a moment to wake up
  initSensors();
  bothFailStreak = 0;
  pmFailStreak = 0;
  suspectLeft = SUSPECT_READINGS_AFTER_RECOVERY;
}

float readBatteryVoltage() {
  return analogRead(VBATPIN) * 2.0 * 3.3 / 1024.0;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && (millis() - t0 < 3000)) { }    // wait up to 3 s for USB, then run anyway

  Serial.println(F("=== Wildfire Sentinel node v2 ==="));
  Wire.begin();
  Wire.setClock(I2C_CLOCK);
  initSensors();

#if ENABLE_RADIO
  pinMode(RFM95_RST, OUTPUT);
  digitalWrite(RFM95_RST, HIGH); delay(10);
  digitalWrite(RFM95_RST, LOW);  delay(10);
  digitalWrite(RFM95_RST, HIGH); delay(10);
  if (rf95.init()) {
    rf95.setFrequency(RF95_FREQ);
    rf95.setTxPower(23, false);
    radioOK = true;
    Serial.println(F("LoRa: OK @ 915 MHz"));
  } else {
    Serial.println(F("LoRa: init FAILED (check antenna + board)"));
  }
#else
  Serial.println(F("LoRa: DISABLED (set ENABLE_RADIO to 1 after attaching the antenna)"));
#endif

  suspectLeft = SUSPECT_READINGS_AFTER_RECOVERY;  // first readings after boot also settle (gas/temp jump), so flag them

  int wdt = Watchdog.enable(8000);       // restart the board if loop() freezes for 8 s
  Serial.print(F("Watchdog: ")); Serial.print(wdt); Serial.println(F(" ms"));
  Serial.println(F("Setup complete.\n"));
}

void loop() {
  Watchdog.reset();

  PM25_AQI_Data d;
  bool pmOK  = aqi.read(&d);
  if (!pmOK) { waitMs(1100); pmOK = aqi.read(&d); }   // retry once: PMSA003I refreshes every 1 s
  bool bmeOK = bme.performReading();

  pmFailStreak = pmOK ? 0 : pmFailStreak + 1;

  // Both sensors silent = the bus is probably stuck. Don't send an empty packet; retry soon.
  if (!pmOK && !bmeOK) {
    bothFailStreak++;
    Serial.println(F("Both sensors failed this cycle"));
    if (bothFailStreak >= 2) recoverBus();
    waitMs(2000);
    return;
  }
  bothFailStreak = 0;
  if (pmFailStreak >= 5) recoverBus();   // PM sensor alone stuck for 5 cycles

  seq++;
  uint8_t flags = 0;
  if (!pmOK)  flags |= F_PM_FAIL;
  if (!bmeOK) flags |= F_BME_FAIL;
  if (suspectLeft > 0) { flags |= F_RECOVERED; suspectLeft--; }

  long pm1 = -1, pm25 = -1, pm10 = -1, n03 = -1, n05 = -1, n10 = -1, n25 = -1, n50 = -1, n100 = -1;
  if (pmOK) {
    pm1 = d.pm10_env;  pm25 = d.pm25_env;  pm10 = d.pm100_env;     // Adafruit naming: pm10_env = PM1.0
    n03 = d.particles_03um; n05 = d.particles_05um; n10 = d.particles_10um;
    n25 = d.particles_25um; n50 = d.particles_50um; n100 = d.particles_100um;
  }
  float temp = NAN, hum = NAN, pres = NAN, gas = NAN;
  if (bmeOK) {
    temp = bme.temperature;
    hum  = bme.humidity;
    pres = bme.pressure / 100.0;
    gas  = bme.gas_resistance / 1000.0;
  }

  String packet = "WS," + String(NODE_ID) + "," + String(seq) + "," + String(millis() / 1000UL)
                + "," + String(pm1) + "," + String(pm25) + "," + String(pm10)
                + "," + String(n03) + "," + String(n05) + "," + String(n10)
                + "," + String(n25) + "," + String(n50) + "," + String(n100)
                + "," + String(gas, 1) + "," + String(temp, 2) + "," + String(hum, 2)
                + "," + String(pres, 1) + "," + String(readBatteryVoltage(), 2)
                + "," + String(flags) + "," + String(recoveries);

  Serial.print(F("TX: ")); Serial.println(packet);

  if (radioOK) {
    uint8_t buf[200];
    uint8_t len = packet.length() < sizeof(buf) - 1 ? packet.length() : sizeof(buf) - 1;
    packet.getBytes(buf, len + 1);
    rf95.send(buf, len);
    rf95.waitPacketSent();
  }

  digitalWrite(LED_BUILTIN, HIGH); delay(25); digitalWrite(LED_BUILTIN, LOW);
  waitMs(SEND_INTERVAL);
}
