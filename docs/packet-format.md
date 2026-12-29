# LoRa Packet Format (v2)

One ASCII, comma-separated line per reading (about 120 bytes):

```
WS,nodeId,seq,uptime_s,pm1,pm25,pm10,n03,n05,n10,n25,n50,n100,gas_kohm,temp_c,humidity,pressure_hpa,vbat,flags,recoveries
```

Example:
```
WS,1,42,2520,180,276,301,30210,8840,1620,98,12,3,54.81,21.43,38.20,1011.62,4.21,0,3
```

| # | Field | Unit | Source |
|---|---|---|---|
| 0 | `WS` | — | Header (identifies a Wildfire Sentinel packet) |
| 1 | `nodeId` | — | Set in firmware (`NODE_ID`) |
| 2 | `seq` | count | Increments each packet; gaps = lost packets |
| 3 | `uptime_s` | s | Seconds since boot |
| 4 | `pm1` | µg/m³ | PMSA003I (standard environmental) |
| 5 | `pm25` | µg/m³ | PMSA003I |
| 6 | `pm10` | µg/m³ | PMSA003I |
| 7 | `n03` | particles/0.1 L | > 0.3 µm |
| 8 | `n05` | particles/0.1 L | > 0.5 µm |
| 9 | `n10` | particles/0.1 L | > 1.0 µm |
| 10 | `n25` | particles/0.1 L | > 2.5 µm |
| 11 | `n50` | particles/0.1 L | > 5.0 µm |
| 12 | `n100` | particles/0.1 L | > 10 µm |
| 13 | `gas_kohm` | kΩ | BME688 gas resistance (lower = more VOCs) |
| 14 | `temp_c` | °C | BME688 |
| 15 | `humidity` | % RH | BME688 |
| 16 | `pressure_hpa` | hPa | BME688 |
| 17 | `vbat` | V | Feather A7 × 2 (shows about 4.2 V on USB with no battery) |
| 18 | `flags` | bitmask | See below |
| 19 | `recoveries` | count | I²C bus recoveries since boot |

## Flags

| Bit | Value | Meaning |
|---|---|---|
| 0 | 1 | PM sensor read failed (PM fields are stale or zero) |
| 1 | 2 | BME sensor read failed |
| 2 | 4 | **Suspect:** within 3 readings of boot or an I²C recovery, while the sensors settle |

Flags combine: `5` = PM failed + suspect.

If **both** sensors fail, no packet is sent; the node attempts recovery instead.

## Notes
- The bin counts are cumulative ("greater than X µm"), so the count in one bin = `n03 − n05`, and so on.
- Gas resistance needs about 30+ minutes of warm-up after power-on before it's comparable between runs.
- v1 packets (before December 2026) had no `flags` or `recoveries` fields. The dashboard parser expects v2.
