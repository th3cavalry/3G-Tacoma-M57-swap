# Phase D: Gateway and ESP32 nodes

> Bench first, then the Toyota side in the running truck (parked, ECM unplugged) before swap day. See [README](README.md).

## D-1 Node power front-end

- **Goal:** each XIAO survives the truck's electrical environment ([subsystems/12](../subsystems/12-controller-allocation.md)).
- **Steps:**
  1. Supply sweep 6 V to 16 V: node keeps running from 9 V up.
  2. Reverse polarity at 13.5 V for 10 s: no damage.
  3. Crank dip: replay the worst dip measured in A-12 (or 6 V for 50 ms).
  4. Spike: a 40 V, 1 ms pulse on the 12 V input if test gear allows.
- **Pass:** no damage in any step; node either rides through the crank dip or reboots and is back on the bus within 500 ms; no brown-out lock-up.

## D-2 Gateway timing

- **Goal:** the gateway never repeats the 10 Hz problem ([gateway-frame-plan](../gateway-frame-plan.md)).
- **Steps:** gateway running the full emulation set on both buses; log 10 minutes with a second logger.
- **Pass:**
  - Every emulated frame's period within plus or minus 10 % of its target, and no gap longer than 2x the target.
  - Counters increment correctly with no repeats or skips (except where a value must be skipped, e.g. 0xF).
  - Checksums valid on 100 % of frames.
  - Bus load below 50 % on each bus.
- **Record:** period table, bus load.

## D-3 Translation accuracy (replay)

- **Steps:** replay A-1 Toyota logs into the gateway; capture the BMW frames it builds. Replay C-4 BMW logs; capture the Toyota frames it builds.
- **Pass:**
  - BMW 0x0CE / 0x1A0 speeds within 1 % (or 0.5 km/h) of the Toyota source at every point.
  - Toyota 0x1C4 RPM within 1 % of BMW 0x0AA; coolant within 1 C; gear always matches.
  - Stale source (stop replay): the derived frames stop within 100 ms, never freeze at the last value.

## D-4 Toyota ECM stand-in in the running truck (ECM unplugged, parked)

- **Goal:** prove the Toyota side of the gateway on the real truck before the swap. Uses A-3's "vanished ID" list.
- **Needs:** ECM unplugged as in A-3; gateway on Bus 2 at the ECM branch; frame set built from A-1 captures (RPM can be a fixed 750 rpm, coolant 85 C, gear P).
- **Steps:** add one group at a time and record what clears:
  1. Alive / network-management frames only (0x2C7, 0x4C1, 0x4C3).
  2. plus RPM 0x1C4 and coolant 0x3BB.
  3. plus gear 0x3BC and 0x1D0 (Toyota).
  4. plus 0x2C1 pedal/torque.
  5. plus config frames (0x498-0x4AF) and cruise "off".
  6. Change gear to N and try 4H -> 4L (stopped).
  7. A/C on with RPM present.
  8. Read DTCs in every module after each group, clear, repeat.
- **Pass:**
  - Tach shows the sent RPM; coolant warning off; PRND shown on the meter.
  - VSC/TRAC lamp off; no active U0100 in the skid control ECU, meter, 4WD ECU, A/C amplifier or main body ECU.
  - 4WD ECU allows H4 <-> L4 with N sent.
  - A/C amplifier does not set B1422 with RPM (and, later, a lock pulse) present.
- **Record:** a table of group added -> lamps / DTCs cleared. Anything still active becomes a new emulation item.

## D-5 Shifter node on the real truck shifter (read-only)

- **Steps:** XIAO #1 inputs tapped on the stock shifter and range switch (high-impedance, optos), stock truck running; drive normally.
- **Pass:** XIAO's decoded position matches the meter / 0x3BC 100 % of the time over 30 minutes of driving, with no false transitions; S / + / - taps decoded correctly every time.

## D-6 NE pulse and start-path node (XIAO #3)

- **Steps:** with A-5 data, XIAO #3 generates the NE pulse from a commanded RPM; scope it against the stock NE signal recorded in A-5. If A-6 showed STAR is blocked without the ECM, bench the XIAO #3 start gate: button + brake + valid Tacoma IG state -> starter relay coil.
- **Pass:** NE waveform amplitude within 10 % and pulses/rev identical to A-5; start gate energizes only when all conditions are true, de-energizes at 500 rpm (simulated) or after a 10 s timeout.

## D-7 A/C node (XIAO #3)

- **Steps:** generate the lock-sensor pulse (from A-9) into the amplifier on the truck, ECM unplugged and gateway sending RPM; A/C on.
- **Pass:** amplifier keeps MGC on (clutch relay energized) for 10 minutes with no B1422; control-valve PWM output drives a test coil at the chosen duty with no overheating.

## D-8 Transfer-case node

- **Steps:** XIAO #2 on the bench ATC700 (C-11) with replayed wheel speeds, gear and 0x39E dial state; switch modes.
- **Pass:** 2WD opens fully; 4H follows the slip logic on replayed slip events; 4L reaches the full-lock count; Toyota 4WD ECU switch emulation (if used) keeps the ECU free of P17AC on the bench.

## D-9 Failure injection

- **Steps:** with all nodes and the gateway running on the bench rig: unplug the gateway, then each node, one at a time, for 2 s; reconnect.
- **Pass:** safety-related outputs go to their safe state (shift lock locked, ATC700 holds or opens, start gate off) within 200 ms; everything recovers without a power cycle; recorded faults match expectations.
