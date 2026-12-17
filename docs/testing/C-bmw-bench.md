# Phase C: BMW modules on the bench

> Modules pulled from the donor, powered from a current-limited bench supply. The 6HP28's controller is inside the mechatronic, so bench the whole transmission or the mechatronic with its plug. The engine is not running, so there is no hydraulic pressure: physical park release and shifting can only be checked in phase E; here we check what the EGS reports over CAN. See [README](README.md).

## C-1 Bench rig build

- **Goal:** a safe, repeatable rig ([subsystems/06](../subsystems/06-power-and-start.md)).
- **Build:** bench supply (13.5 V, current limit) with a car battery in parallel for high loads; main fuse; KL30 to DDE main relay contacts; a "KL15" relay with a switch for its coil (replaces CAS); 15WUP from the same relay system; PT-CAN trunk with two 120 ohm resistors (or module terminators per B-3); logger on the trunk; ISTA/INPA cable on the D-CAN/OBD pins of the DDE.
- **Pass:**
  - Trunk reads 60 ohm (54-66 ohm) with power off.
  - KL15 and 15WUP switch cleanly (no chatter) and read within 0.3 V of supply under load.
  - Every circuit fused at or below its wire rating.
- **Record:** rig schematic photo, measured values.

## C-2 Original flash backups (do first)

- **Goal:** reversibility before any change ([subsystems/14](../subsystems/14-immobiliser-and-security.md)).
- **Steps:** read the full DDE and EGS flash/EEPROM with the chosen tool; read twice; compare.
- **Pass:** two reads are byte-identical; files stored in two places off the repo; checksums noted.
- **Record:** file names and SHA-256 hashes only (no dumps in the repo).

## C-3 DDE power-up, wake and after-run

- **Goal:** confirm the DDE wake and main-relay behaviour ([subsystems/05](../subsystems/05-dde.md)).
- **Steps:**
  1. KL30 only: measure sleep current for 5 minutes.
  2. Raise 15WUP / KL15: confirm the DDE pulls in the main relay and starts transmitting.
  3. Drop KL15: time until the main relay drops out; log current during after-run.
- **Pass:**
  - Sleep current below 10 mA after settling.
  - Main relay pulls in within 500 ms of KL15 / 15WUP.
  - After-run relay drop-out recorded (expected roughly 15-30 s per overseas sources) and repeatable within 20 %.
- **Record:** currents, timings, which pin(s) actually wake it.

## C-4 PT-CAN frame inventory

- **Goal:** what DDE7.3 and GS19D send on their own, at what rate, with what counters/checksums ([gateway-frame-plan](../gateway-frame-plan.md)).
- **Steps:**
  1. DDE alone, KL15 on, 5 minutes of logging.
  2. EGS alone, 5 minutes.
  3. Both together, 5 minutes.
  4. Confirm bitrate (expect 500 kbps; no error frames).
- **Pass:**
  - Bitrate confirmed with zero error frames.
  - Table of every ID with period (min/avg/max) and DLC.
  - For 0x0A8, 0x0AA, 0x1D0 (and 0x3B4, 0x332, 0x308, 0x492 if present), counter position and checksum method identified and checked against the E9x formulas; each marked confirmed or different.
- **Record:** frame table; update [can-reference](../can-reference.md).

## C-5 Fault baseline before changes

- **Steps:** with the original (paired) software, read DDE and EGS fault memory after 2 minutes of KL15, clear, repeat.
- **Pass:** list of faults that return after clearing, with codes and texts.
- **Record:** fault list. This is the "everything missing" baseline.

## C-6 After immobiliser removal

- **Goal:** prove the removal worked and see what is left.
- **Steps:** after the service, repeat C-3, C-4, C-5.
- **Pass:**
  - Same frames and rates as C-4 (removal did not break CAN).
  - Immobiliser / EWS-related faults gone or reduced to stored, non-active entries.
  - EGS reports a state that allows leaving P (over CAN, with brake and selector frames present) in C-7.
- **Record:** before/after fault list.

## C-7 EGS required-frames matrix

- **Goal:** the minimum frame set this GS19D needs ([gateway-frame-plan](../gateway-frame-plan.md), [subsystems/07](../subsystems/07-egs-6hp28.md)).
- **Needs:** gateway (or a XIAO) sending synthetic frames: 0x130, 0x2FC, 0x0CE, 0x1A0, 0x19E, 0x0B6, 0x3B4 (if the DDE does not), KOMBI set, and the GWS emulator 0x198.
- **Steps:**
  1. Send the full set at native rates (from C-4 and published rates); read EGS faults after 2 minutes; clear.
  2. Remove one frame at a time; read faults after 2 minutes; restore.
  3. Repeat step 1 at half rate and at 10 Hz for the full set to check the rate sensitivity reported on the E65.
- **Pass:**
  - With the full set: no active EGS faults except a LIN-related one (CF2F) if no LIN is sent.
  - A table of frame removed -> fault code(s) appearing.
  - Rate test shows whether the EGS faults at reduced rates.
- **Record:** the matrix. Frames that cause no fault when removed are dropped from the must-have list.

## C-8 GWS emulator acceptance

- **Goal:** the XIAO #1 selector frames are accepted ([shifter](../shifter.md), [subsystems/10](../subsystems/10-shifter-brake-interlock.md)).
- **Steps:**
  1. Toyota shifter and range switch wired to XIAO #1 on the bench.
  2. With brake state = pressed (via 0x0A8 from the DDE, or the DDE brake inputs), select R, N, D, S, +, -, P.
  3. Watch the EGS reply (display frame, 0x1D2 or other) and fault memory.
  4. Pull the XIAO off the bus for 1 s, reconnect.
- **Pass:**
  - EGS display frame follows every selection within 200 ms.
  - No CF30 / CF2B active; CF2F (LIN) allowed only as stored if no LIN is sent.
  - On bus loss the EGS goes to its defined fallback and recovers without a power cycle (or the behaviour is recorded).
- **Record:** selection -> reported gear table, latency, faults.

## C-9 Shift-lock solenoid driver

- **Steps:** Toyota shifter solenoid on XIAO #1 MOSFET; test the unlock rule (brake pressed and KL15 on and P).
- **Pass:** unlocks only when all three are true; locks within 100 ms when any goes false; stale brake data (stop sending for 300 ms) locks it; solenoid and MOSFET temperature rise below 30 C over 10 minutes energized.

## C-10 Pedal and brake switch into the DDE

- **Steps:** BMW pedal and brake switch (or the Toyota STP/ST1- simulation) wired per B-2/B-4; watch DDE live data in ISTA/INPA while moving the pedal and pressing the brake.
- **Pass:** pedal reads 0 % at rest and 100 % at full with no plausibility fault; brake light and brake test switch states change together (within 50 ms) with no plausibility fault; 0x0A8 brake bit follows.

## C-11 ATC700 motor and sensors

- **Goal:** characterize the actuator for XIAO #2 ([subsystems/04](../subsystems/04-4x4-and-atc700.md)).
- **Needs:** ATC700 on a stand; BTS7960 driver with current limit; Hall inputs to XIAO #2.
- **Steps:**
  1. 25 % PWM each way; read Hall counts; find both end stops by current rise.
  2. Record current vs position; stall current at each end (short bursts).
  3. Repeat 10 times.
- **Pass:** Hall count between end stops repeatable within 2 %; stall detection triggers within 100 ms at a set current threshold; no driver or motor overheating (driver below 80 C).
- **Record:** counts, currents, the chosen current limit.

## C-12 EKP (only if kept)

- **Steps:** EKP on the trunk with 15WUP; check 0x335 and DDE fault 49B8.
- **Pass:** 0x335 present at a steady period; 49B8 not active; pump drive output switches a test load.
