# Experiment Protocol

## Research question
In early smoke exposure, do **VOC gas, temperature rise and humidity drop** change **before** PM2.5 rises, and by how much? Can **multi-sensor fusion plus particle size bins** separate wildfire-type smoke from common false alarms (grills, cars, cooking)?

## Hypotheses
- **H1:** BME688 gas resistance drops measurably before PM2.5 crosses its alert threshold when the smoke source is upwind.
- **H2:** A fused rule (PM2.5 + gas + temperature/humidity + size-bin ratio + duration) has a lower false-alarm rate than a PM2.5-only threshold, with equal or better detection.
- **H0:** No consistent lead time, and fusion does no better than PM2.5 alone.

## Variables

| Independent | Dependent | Controlled |
|---|---|---|
| Smoke source type (vegetation, charcoal grill, cooking, vehicle exhaust, clean air) | Time from source start to each signal's threshold crossing; detection yes/no; false alarms | Node hardware + firmware version; sensor warm-up (gas reading stable for at least 30 min); sample interval; distance from source; recorded wind direction |
| Distance / wind (field phase) | Lead time (s) of gas, T/RH vs PM2.5 | |

## Track A: Bench and backyard (now to February)
1. **Baseline:** 24 h of clean-air readings per node, to get per-node noise and drift (mean ± SD for every channel).
2. **Nuisance sources:** at a fixed distance, stand-alone, outdoors, adult supervising, run at least 5 trials each:
   - charcoal grill;
   - stovetop cooking (indoors with the node in the kitchen);
   - idling car at the tailpipe distance limit;
   - incense / candle.
3. **Small vegetation smoke:** only where legal and supervised, e.g. a few dry leaves in a fire-safe container, outdoors, with a water source and an adult present, following local burn rules. Log the date, source, distance, wind, temperature and humidity for every trial.
4. Each trial runs 5 min of baseline, then source on (logged timestamp), then until signals return to baseline.

## Track B: Controlled burns (spring, if approved)
- Joins scheduled prescribed or training burns **only with the fire agency's permission and supervision**.
- Uses 2–3 nodes at measured distances downwind and crosswind of the burn.
- Uses the agency's ignition time as t = 0.

## Analysis
- **Threshold crossing:** the first reading more than 3 SD from the trial's own baseline, held for at least 2 consecutive readings.
- **Lead time** = t(gas) − t(PM2.5); same for temperature and humidity. Report the median and range across trials, by source.
- **Size-bin feature:** ratio of fine (0.3–1.0 µm) to coarse (2.5–10 µm) counts, compared by source.
- **Classifier:** start with a simple rule-based fusion and compare against a PM2.5-only threshold. Build a confusion matrix: detection rate and false-alarm rate.
- **Data quality:** readings flagged *suspect* (flag 4) are excluded. Each trial's report states how many readings were dropped.

## Success targets
- Lead time reported with an honest spread, even if it's zero or negative. A null result is still a result.
- The fused rule cuts false alarms by at least 50 % vs PM2.5-only, at equal detection rate, on Track A data.
- Nodes run 7+ days unattended without data gaps over 5 %.

## Safety and approvals
- **Scientific Review Committee (SRC) approval is required before any burn or combustion trial.** No trials until it's approved.
- An adult supervises every combustion trial, with a fire extinguisher and water on hand. No trials on red-flag or high-wind days. Local burn rules are followed.
- No equipment goes on private or common land without **written permission** from the owner or HOA.
- Field controlled-burn data is collected only under fire-agency supervision.
- RF: legal 915 MHz ISM band, low power, and an antenna is always attached before transmitting.
