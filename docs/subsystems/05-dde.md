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

## Power / wake concept (`untested`)

```
KL30 (fused) --> DDE main relay contacts --> DDE KL87 supplies, glow plug module, (EKP)
DDE "main relay activation" output --> relay coil  (DDE self-holds for after-run)
CAS3 KL15 --> DDE KL15 input;  CAS3 15WUP --> DDE wake input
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

Masks per repo plan: CD87, 4992, 4C03, 4BF3 (unless A/C frame is supplied), 49B8 (unless EKP kept). Fans and glow plugs stay DDE-native.

## Failure modes

DDE never wakes (15WUP missing). Main relay chatters (bad supply, reported on forums `unconfirmed`). Brake plausibility fault (limp, no cruise).

## Bench tests

- [ ] Bench harness: fused KL30, main relay, CAS3. Measure current at sleep, KL15 and after-run.
- [ ] Read DDE faults with ISTA/INPA; match each to a module in [modules](../modules.md).

## Sources

1. [7post E91 330d DDE wiring post](https://7post.com/forums/showthread.php?p=32786377)
2. [fekzen standalone notes](https://www.fekzen.se/standalone/)
3. [M57N standalone PDF](https://cdn.shopify.com/s/files/1/0623/8417/7301/files/M57N_standalone.pdf?v=1732906835)
4. [fabiosoftware EDC16 M57 pinout](https://fabiosoftware.net/bosch-edc16-bmw-m57d25tu-m57d30tu-m57d30tu2/)
