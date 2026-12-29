# Wildfire Sentinel — First Prototype: Parts & Build/Test Guide

*Scope: the FIRST prototype = one working sensor node on the bench + the home gateway, proving the full chain sensors → node → LoRa → gateway → data. Weatherproofing, solar, and the low-power primary battery come LATER, when this moves outdoors.*

---

## Part 1 — Parts for the first prototype

### The sensor node (bench version)

| Part | What it does | How it works with the others |
|---|---|---|
| **Feather M0 RFM95 (900 MHz)** | The brain + the radio in one board. Runs your firmware, reads the sensors, builds the data packet, and transmits it. | It's the hub everything plugs into: it powers the sensors from its 3.3 V pin, talks to them over I²C, and drives the LoRa radio out to the antenna. |
| **PMSA003I air-quality sensor** | Laser particle counter → PM1.0 / PM2.5 / PM10. This is your **smoke** signal. | Connects to the Feather's **I²C bus** (shared 2-wire data line). The Feather asks it for a reading, gets back particle numbers. |
| **BME688 sensor** | VOC **gas** + temperature + humidity + pressure. Your **early** signal — the heart of the "gas before smoke" research. | Sits on the **same I²C bus** as the PM sensor. Both share two wires; each has a unique address so the Feather talks to them one at a time. |
| **915 MHz antenna + uFL→SMA pigtail** | Turns the radio's electrical signal into the radio wave that reaches your gateway. | Plugs into the Feather's radio (uFL connector). **Never power the radio without it** — transmitting with no antenna can damage the radio. |
| **STEMMA QT / Qwiic cables ×2** | Pre-made 4-wire cables that carry power + the I²C data lines. | This is *how* the two sensors physically join the Feather's I²C bus — plug-and-play, no soldering to get started. |
| **Breadboard + jumper wires** | A solderless board to hold everything and make/break connections freely. | The temporary "workbench" that ties the Feather, power, and any loose parts together while you experiment. |
| **USB micro-B DATA cable** | Powers the node and flashes your code onto the Feather during bench work. | Your laptop → Feather. Also how you read the serial monitor to see live sensor values. (Must be a *data* cable, not charge-only.) |
| *(optional now)* **LiPo battery** | Lets you run the node untethered for a bench battery test. | Plugs into the Feather's battery port. *(The LiSOCl₂ primary cell + pulse capacitor are deferred to the low-power field build.)* |

### The home gateway

| Part | What it does | How it works with the others |
|---|---|---|
| **Raspberry Pi Zero 2 W** | Small Linux computer that receives packets and forwards them to your laptop/cloud. | Hosts the concentrator and runs the packet-forwarder software. |
| **RAK2287 concentrator + Pi HAT** | 8-channel LoRa receiver — "hears" the node (and, later, the whole network). | The Pi HAT mates it to the Pi; together they catch the node's transmission and hand the decoded packet to the Pi. |
| **Gateway antenna + pigtail** | Receives the node's radio wave. | Feeds the concentrator; a higher-gain antenna than the node's improves reception. |
| **microSD card + 5 V power supply** | Boots the Pi's OS/software; powers it 24/7. | Standard Pi support parts. |

### Deferred to the FIELD build (NOT needed for the first prototype)

Weatherproof enclosure · vented membrane · cable glands · solar panel + charge controller + LiFePO₄ · LiSOCl₂ primary cell + pulse capacitor · soldered perfboard/FeatherWing. *You add these once the bench prototype works and you're hardening it for outdoor deployment.*

---

## Part 2 — How it all connects (the one-paragraph mental model)

The **Feather is the center of everything.** Power comes in over USB and the Feather's regulator feeds 3.3 V to both sensors. The two sensors share one **I²C bus** — the same two data wires daisy-chained through the STEMMA QT cables — and because each sensor has a different address, the Feather can read them one at a time. Every cycle, the firmware reads the PM sensor and the BME688, bundles the values into a small packet, and pushes it to the **built-in LoRa radio**, which sends it out through the **antenna**. Across the room (later, across the hills) the **gateway's antenna + concentrator** catch that radio wave, the **Pi** decodes it and forwards it to your **laptop/cloud**, where you log and analyze it. Power rail + I²C bus + radio link — three simple connections is the whole node.

---

## Part 3 — Build progression: breadboard → soldered → enclosure

Your instinct is exactly right. Build it in three stages, and don't skip ahead — each stage de-risks the next.

**Stage 1 — Breadboard / plug-in prototype.** Because your sensors use STEMMA QT connectors, "breadboarding" here is mostly plugging the sensors into the Feather and setting it on a breadboard for any loose parts. *Why start here:* connections are temporary, so mistakes are free — you can rewire, swap a sensor, or fix firmware in seconds. This is where you get the code working and confirm every part functions. **Do all your debugging here.**

**Stage 2 — Soldered protoboard.** Once the circuit is proven and you're not changing it anymore, move it onto a soldered perfboard (or an Adafruit "FeatherWing proto" board that stacks right onto the Feather). *Why solder:* breadboard connections wiggle loose and are unreliable the moment you move the device — useless outdoors. Soldering makes permanent, rugged connections and shrinks the whole thing down. **Freeze the design first, then solder.**

**Stage 3 — Enclosure + field hardening.** Mount the soldered board in the weatherproof enclosure, add the vent + cable gland, switch to battery/solar power (with the pulse capacitor), and deploy. This is the field build, after the science is proven.

> Rule of thumb: **breadboard to learn, solder to trust, enclose to deploy.**

---

## Part 4 — How to test the first prototype (staged bring-up)

Test each subsystem *by itself* before combining them — that way, when something breaks, you know exactly which part to blame. This is standard engineering practice and makes great documentation for your writeup.

1. **Power & program.** Plug the Feather into USB, upload a blink sketch. Confirms the board and toolchain work. ✅ before anything else.
2. **Radio link (dummy data).** Program the node to send a "hello" packet and the gateway to receive it. Get this link working with fake data *before* adding sensors — it isolates radio problems from sensor problems.
3. **Each sensor alone.** Read the PM sensor over I²C and print values to the serial monitor; then do the same for the BME688. Wave a little smoke near the PM sensor and breathe near the gas sensor to confirm the numbers respond.
4. **Integrate.** Now have the node read *both* sensors, package a real packet, and transmit it; confirm the gateway receives it and you can log it to a file. This is your full chain working end-to-end. ✅ = "first prototype complete."
5. **Stability / baseline run.** Let it run for hours to days on the bench. Confirm it doesn't crash, drift, or drop packets, and start collecting "normal" baseline data.
6. **The science test (controlled burn — Track A).** Expose the node to a controlled small combustion source (supervised, measured distance) and log how **gas responds vs. PM** over time. Measuring that lead time is your headline research result. *(You can run this on your existing AirSense unit in parallel while you build the LoRa node, since AirSense already has both sensors.)*
7. **Range test (later).** Walk the node away from the gateway and record where the link holds, to characterize real LoRa range in your terrain.

**One safety note carried from the design:** always have the antenna attached before powering the radio, and do any combustion testing supervised, outdoors, with water/extinguisher on hand — and remember the SRC approval gate applies before "official" burn experiments.
