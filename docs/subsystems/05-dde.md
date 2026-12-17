# 05 DDE7.3 (EDC17CP09) integration

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

The DDE powers up, wakes, starts and runs standalone, with timeouts for missing modules masked in its calibration ([EDC17CP09-Swap-Library](https://github.com/th3cavalry/EDC17CP09-Swap-Library)).

## Pin data status

**No verified DDE7.3 pin table for the E70 35d was found.** Everything below is from other ECUs or unconfirmed:

| Claim | Status | Source |
|---|---|---|
| Diesel EDC17-era connector named X20001; KL15 from CAS to X20001/12; PT-CAN on X20001/19 and /20 | `unconfirmed` | 7post forum [1] |
| An AI answer gave 94-pin + 60-pin modules, GND 1/3/5, KL30/KL87 8/13, PT-CAN 19/20, named X2411-X2414 | `unconfirmed` (X2411 names are EDC16-era; PT-CAN 19/20 agrees with [1]) | AI paste |
| N47/N57 EDC17 vehicle connector: 1/3/5 DDE supply via fuse, 2/4/6 ground, 7 terminal 15 wake-up, 33 PT-CAN low | `analogy` / `unconfirmed` | fekzen standalone [2] |
| BMW diesel ECUs take two brake lines: "brake light" and "brake light test" | `analogy` | [3][4] |
| DDE main relay is driven by the DDE ("activation, DDE relay", EDC16 X2411-44) | `analogy` | [4] |

Fastest real fix: get the A-number connector views for the E70 M57 DDE from BMW wiring documentation and ohm the donor harness.

### Best analogy so far: N57 EDC17CP09/CP45 (`analogy`, fekzen [2] cross-checked with an e90post pinout [5])

| X20001 (40-pin) | Function | Notes |
|---|---|---|
| 3 | Brake light switch | both sources |
| 7 | Start signal / start enable from CAS | both sources; may be A_S_Start |
| 11 | Brake light test switch | fekzen |
| 12 | Terminal 15 from CAS | fekzen; one forum says absent on a 3/2010 N57 |
| 13 | Terminal 15 wake-up | fekzen |
| 16 | TD engine-speed output | fekzen |
| 18, 23 | Pedal grounds | |
| 19 / 20 | PT-CAN low / high | fekzen + two E9x posts |
| 25 | "Signal, engine start" from CAS | fekzen; e90post says unused (conflict) |
| 28, 29 | Pedal signals | |
| 38, 39 | Pedal supplies | |
| 10 | Electric fan activation | fekzen |
| 1 / 9 | NOx sensor CAN | e90post only (BluePerformance?) |

Power connector (8-pin, called X20002 on a forum): 2 = main relay activation, 3/5/7 = ground, 4/6/8 = KL87 from fuse F03. **No separate KL30 pin**: the DDE wakes on KL15-WUP and powers itself through the main relay (E9x N57 relay K2003a; the DDE switches the coil ground) [1][5].

CAS-to-DDE lines (X20001/7, /12, /25 in the analogy table): in the E70 the CAS3 holds the start relay and talks to the DDE over A_S_Start (`listed`, BMW ST605 CAS3). **This build has no CAS3** ([06](06-power-and-start.md)): KL15 (/12) and 15WUP (/13) come from the BMW KL15 relay; /7 and /25 are left open unless the bench shows the DDE needs a start signal; CAS-related faults are masked.

No A/C compressor output found on the DDE (in the E70 the IHKA/JBE drive the compressor; neither is in this build, see [13](13-air-conditioning.md)).

## Power / wake concept (`untested`)

```
KL30 (fused) --> DDE main relay contacts (relay, not DDE) --> DDE KL87 pins, glow plug module, (EKP)
DDE "main relay activation" output --> relay coil  (DDE self-holds for after-run)
BMW KL15 relay (page 06) --> DDE KL15 input (/12);  15WUP --> DDE wake input (/13)
PT-CAN <--> DDE
```

## Inputs and handling

| Input | Source | Handling |
|---|---|---|
| Brake + brake test | Toyota stop-lamp switch, both contacts | Hard-wired, see [09](09-brake-pedal.md) |
| Clutch | none (automatic) | leave per calibration `untested` |
| Accelerator | BMW pedal module | see [11](11-accelerator-and-fuel.md) |
| A/C request / load | Tacoma A/C amplifier via gateway | see [13](13-air-conditioning.md); clears or masks 4BF3 |
| IBS / alternator | BMW alternator, BSD line | keep `untested` |
| Vehicle speed | 0x1A0 from gateway | avoids 3F62 |

Masks per repo plan: CD87, 4992, 4C03, 4BF3 (unless A/C frame is supplied), 49B8 (unless EKP kept), plus CAS/EWS-interface and JBE faults found on the bench. Fans and glow plugs stay DDE-native.

## Overseas lessons (2026-12-16)

- After-run: the DDE holds its main relay roughly 15-30 s after KL15 off (House of Torque, DDE4-6). Never cut DDE KL30 while it is awake; put the race kill switch on KL15 and the starter path.
- Wire sizes (BMW): 6.0 mm2 main-relay feed, 2.5 mm2 ECU supplies.
- Oil lamp: wire to the pressure switch directly. No charge-lamp output on DDE5/6; expect the same on DDE7.3, so show battery voltage on the Tacoma meter or a gauge.
- First harness check (House of Torque, M57N): with ignition on, MAF pin 1 and turbo actuator pin 1 should have 12 V.
- Fekzen pin 10 (fan) conflicts with an e90post sheet (fan cut-out relay); pin 1 is NOx CAN on one source. The US 35d has NOx sensors, so check pin 1 on the donor.

## Failure modes

DDE never wakes (15WUP missing). Main relay chatters (bad supply, reported on forums `unconfirmed`). Brake plausibility fault (limp, no cruise).

## Bench tests

- [ ] Bench harness: fused KL30, main relay, KL15/15WUP relay (no CAS3). Measure current at sleep, KL15 and after-run.
- [ ] Read DDE faults with ISTA/INPA; match each to a module in [modules](../modules.md).

## Sources

1. [7post E91 330d DDE wiring post](https://7post.com/forums/showthread.php?p=32786377)
2. [fekzen standalone notes](https://www.fekzen.se/standalone/)
3. [M57N standalone PDF](https://cdn.shopify.com/s/files/1/0623/8417/7301/files/M57N_standalone.pdf?v=1732906835)
4. [fabiosoftware EDC16 M57 pinout](https://fabiosoftware.net/bosch-edc16-bmw-m57d25tu-m57d30tu-m57d30tu2/)
5. [e90post N57 DDE wiring post](https://www.e90post.com/forums/showthread.php?p=29738809)
