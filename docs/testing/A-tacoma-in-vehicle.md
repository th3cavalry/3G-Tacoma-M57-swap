# Phase A: Tacoma in-vehicle tests (truck whole and driven)

> Done before the swap, with the stock 2GR-FKS and ECM in place. All tests are reversible. See [README](README.md) for format and safety.

## A-1 Full CAN baseline capture

- **Goal:** record every Toyota frame with the ECM present, so the gateway has something to copy ([gateway-frame-plan](../gateway-frame-plan.md), [tacoma-can-map](../tacoma-can-map.md)).
- **Needs:** two-channel logger; tap points: OBD port (DW CAN) and Bus 2 at the ECM branch (back-probe the ECM CANH/CANL, E13-27 / E13-35 per the manual).
- **Steps:** log both points at the same time for each scenario, 2-5 minutes each, with a spoken or written timestamp note:
  1. Key off, doors closed (sleep traffic).
  2. ACC only; then IG on, engine off.
  3. Crank and start; idle cold; idle warm.
  4. Rev to 2,000 and 3,000 rpm in P.
  5. Shifter P-R-N-D-S, S1 to S6 with +/-, back to P, engine running, brake held.
  6. Drive: 0-60 mph, steady cruise, coast, hard braking, cruise control on/set/resume/cancel.
  7. 2H -> 4H -> 4L -> 4H -> 2H (stopped, in N for 4L).
  8. A/C on, off, temperature dial cold to hot, fan speeds.
  9. VSC off / TRAC off button; traction event on loose ground if safe.
  10. Headlights, turn signals, doors, locks (to separate body frames).
- **Pass:**
  - No logger error frames or buffer overruns.
  - Both tap points captured for every scenario.
  - Every ID in the community DBC (131) seen at least once, or listed as "not seen" with the scenario.
- **Record:** log files named `A1_<scenario>_<busname>_<date>`; table of ID, DLC, period (min/avg/max), which scenarios it appears in; bus bitrate confirmed (expected 500 kbps).

## A-2 Checksum and rate check on captured frames

- **Goal:** confirm the Toyota checksum and native periods the gateway must match.
- **Needs:** A-1 logs; a script.
- **Steps:**
  1. For each frame with a candidate checksum byte (0x0B4, 0x1C4, 0x2C1, 0x1D2, 0x3BC, 0x220, 0x1D0, 0x237...), compute (ID high + ID low + DLC + data bytes except the last) AND 0xFF and compare.
  2. For each frame, compute period statistics and look for counters (bytes that increment).
- **Pass:**
  - The checksum matches on 100 % of frames for each frame it is claimed for (one mismatch means that frame uses something else; mark it).
  - Period recorded for every ID; jitter (max minus min) noted.
- **Record:** a table of ID, checksum method (confirmed / not / none), counter location, period. Update [tacoma-can-map](../tacoma-can-map.md).

## A-3 ECM-unplugged frame and DTC inventory

- **Goal:** find exactly which frames the ECM sends (the gateway's emulation list) and what every other module does without them.
- **Needs:** battery negative disconnected to unplug the ECM connectors; logger on OBD and Bus 2; Techstream.
- **Steps:**
  1. Battery off, unplug all ECM connectors, battery on.
  2. IG on (button, brake not pressed). Log both buses 5 minutes.
  3. Note every lamp, gauge and message on the meter (photo).
  4. Read DTCs and data lists in every module with Techstream (skid control, meter, 4WD, A/C, certification, main body, Central Gateway, EPS, airbag read-only).
  5. Try the 4WD dial and A/C button and note the response.
  6. Battery off, reconnect ECM, battery on, clear codes, start and confirm normal.
- **Pass:**
  - Diff of A-1 (IG on, engine off) vs A-3 gives a clean list of IDs that vanished.
  - Every module's DTCs and fail-safe behaviour recorded.
  - Truck starts and runs normally after reconnection, with no DTCs left after clearing.
- **Record:** "vanished ID" list (the must-emulate list), DTC list per module, meter photo. Feeds D-4.

## A-4 Targeted event captures

- **Goal:** find frame IDs not yet known: MIL request, odometer, airbag collision signal path, speed tolerance, charge lamp, cruise switches.
- **Needs:** logger; Techstream active tests.
- **Steps:**
  1. Techstream active test "Check Engine indicator" (meter) on/off while logging; repeat 3 times.
  2. Log while the odometer rolls over a mile; look for an incrementing value.
  3. Charge lamp: log at key on engine off vs running.
  4. Cruise switch positions (main, set, resume, cancel) while parked and driving.
  5. Airbag collision signal: do **not** trigger anything. Identify it from the manual only.
- **Pass:** each event maps to one ID and bit that changes only with that event, reproduced 3 times.
- **Record:** ID, byte/bit, values; update [tacoma-can-map](../tacoma-can-map.md).

## A-5 NE engine-speed wire to the certification ECU

- **Goal:** the certification ECU compares a hard-wired NE pulse with CAN RPM (B2286 / P0335). Learn the signal so a node can reproduce it ([gateway-frame-plan](../gateway-frame-plan.md)).
- **Needs:** scope; back-probe at certification ECU C27-14 (NE) or ECM NEO; ground reference.
- **Steps:** scope at idle, 1,500, 2,500 rpm, and during cranking; read RPM on Techstream at the same time.
- **Pass:** waveform type (square / other), high and low voltage, and pulses per revolution determined (frequency / (RPM / 60)), consistent across all three speeds within 2 %.
- **Record:** scope screenshots, amplitude, duty cycle, pulses per rev.

## A-6 Smart key power modes and STAR with the ECM unplugged

- **Goal:** settle the biggest start-path unknown: does the certification ECU still switch ACC / IG and issue STAR without the ECM ([subsystems/06](../subsystems/06-power-and-start.md))? Diagnose only; do not modify the Toyota system.
- **Needs:** ECM unplugged as in A-3; meter or DMM on the ST relay coil feed (STAR, C27-12) and IG1 / IG2 / ACC relay outputs; Techstream data list for the certification ECU. **Unplug the starter motor main feed or the ST relay contact side** so nothing cranks.
- **Steps:**
  1. Press the button without brake: record ACC, then IG.
  2. Brake pressed, in P, press the button: record STAR voltage and duration.
  3. Press and hold: record duration.
  4. Read certification ECU data list items (engine start request, EFI code receive) and DTCs.
  5. Repeat steps 1-3 with the ECM connected and starter disabled, for comparison.
- **Pass (as a finding, not pass/fail):** for each step, whether ACC / IG / STAR appear and for how long. The expected-from-manual behaviour is STAR cut at about 6 s (press) or up to 30 s (hold) with no RPM.
- **Record:** table of step, ACC, IG1, IG2, STAR, duration, data list values, DTCs. Decide the start path in [subsystems/06](../subsystems/06-power-and-start.md).

## A-7 Stop-lamp switch signals

- **Goal:** confirm STP and ST1- at the ECM connector, for the BMW brake chain ([subsystems/09](../subsystems/09-brake-pedal.md)).
- **Needs:** DMM / scope; back-probe E13-16 (STP) and E13-15 (ST1-).
- **Steps:** IG on; slowly press and release the pedal 5 times; scope both together.
- **Pass:**
  - STP 11-14 V pressed, below 1.5 V released.
  - ST1- 11-14 V released, below 1 V pressed.
  - Switching points within the first 15 mm of pedal travel; any overlap or gap between the two recorded in ms during a fast press.
- **Record:** voltages, scope capture of the crossover.

## A-8 Shifter and range switch

- **Goal:** settle the shifter questions in [shifter](../shifter.md).
- **Needs:** DMM; back-probe range switch P1 and shifter T23; Techstream data list.
- **Steps:**
  1. IG on: back-probe each P1 pin in P, R, N, D (and S); record voltages.
  2. T23: record voltages on every pin in D, S, holding +, holding -.
  3. Unplug test: IG on, unplug P1, note whether the console PRNDL lights and the meter PRND go dark. Reconnect, clear codes.
  4. Count pins on every shifter connector; note part number on the shifter.
- **Pass:**
  - Exactly one P/R/N/D output high per position (11-14 V), the others below 1 V.
  - T23 S at IG voltage in S/+/-; SFTU / SFTD drop below 1 V only while held.
  - Unplug test gives a clear answer (both dark, or console still lit).
- **Record:** pin map table from measurements (replaces the `unconfirmed` rows), photos of connectors.

## A-9 A/C compressor lock sensor

- **Goal:** learn the lock-sensor signal so XIAO #3 can reproduce it ([subsystems/13](../subsystems/13-air-conditioning.md)).
- **Needs:** scope; back-probe amplifier A14-4 (LOCK) and A14-33 (SG-1), or compressor A1-2 / A1-3.
- **Steps:** A/C on at idle, 1,500 and 2,500 rpm; A/C off (compressor freewheeling or stopped).
- **Pass:** waveform type, amplitude and pulses per compressor revolution determined (compare with RPM and the pulley ratio); consistent across speeds within 3 %.
- **Record:** scope captures, pulses per rev, amplitude.

## A-10 Accelerator pedal (only if the Toyota pedal might be kept)

- **Goal:** VPA / VPA2 values for the conditioner fallback ([subsystems/11](../subsystems/11-accelerator-and-fuel.md)).
- **Steps:** IG on, engine off; record VPA and VPA2 at rest, 25 %, 50 %, 75 % and full.
- **Pass:** both tracks linear (R squared at least 0.99); values recorded at every point.
- **Record:** table and plot.

## A-11 4WD system signals

- **Goal:** record the 4WD ECU's real switch and actuator patterns for the ATC700 node ([subsystems/04](../subsystems/04-4x4-and-atc700.md)).
- **Needs:** back-probe 4WD ECU F13-13 (LO), F13-14 (2-4), F13-1 (4WD), F13-3 (4WDL), F13-9/10/11 (TL3/TL2/TL1), F12-7/8 (TM2/TM1), F13-2 / 7 / 8 (ADD, DL2, DL1); scope on TM1/TM2 and DM1/DM2.
- **Steps:** cycle 2H -> 4H -> 4L -> 4H -> 2H, logging all lines plus CAN 0x39E.
- **Pass:**
  - Steady-state voltages match the manual table for each mode (below 1.5 V vs 10-14 V).
  - TM and DM motor pulse durations and currents recorded per shift.
  - 0x39E values match 0x00 / 0x08 / 0x09 with the transition values.
- **Record:** a timing diagram per shift, motor current if measured.

## A-12 Tacoma power supply baseline

- **Goal:** know the electrical environment the nodes will live in.
- **Steps:** scope battery voltage during crank, at idle, with headlights + A/C + fan on high; note the worst dip and any spikes.
- **Pass:** values recorded; minimum during crank and maximum spike noted.
- **Record:** captures. Feeds the node power front-end design ([subsystems/12](../subsystems/12-controller-allocation.md)).
