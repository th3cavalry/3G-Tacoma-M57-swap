# 06 Power-up and start (no CAS3)

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

**Decision (2026-12-16): no CAS3, no JBE, no K-CAN.** The DDE and EGS have their immobiliser function removed (done by a flashing service on the owner's modules; not documented here). Keep full original flash backups off the repo. Security is covered in [14](14-immobiliser-and-security.md).

## Goal

Without the CAS3, something else has to do its jobs:

| CAS3 job in the E70 | Replacement in this build |
|---|---|
| Make KL15 (ignition) | relay fed from a Tacoma ignition output |
| Make 15WUP (PT-CAN wake-up line) | same relay, or a second relay (15WUP is a plain 12 V line in E9x bench setups, `analogy`) |
| Make KL50 (starter) and decide when to crank | Tacoma smart key STAR output, through a P/N interlock, to the BMW starter relay |
| Read P/N from the EGS for start permission | EGS P/N direct wire (pin 10, `analogy`) in the starter relay path |
| Send 0x130 terminal status on PT-CAN | gateway sends 0x130 (ignition state only) |
| Send 0x2FC locking | gateway sends it only if the EGS or DDE complain without it |
| Immobiliser pairing with DDE and EGS | removed in both modules |

## Findings

| Claim | Status | Source |
|---|---|---|
| 0x130 is the ignition/terminal status frame, sent every 100 ms | `listed` (E9x forum) | [1] |
| Example E9x K-CAN payload for "T15 on": `45 42 69 8F E2` (byte 4 = counter + checksum) | `analogy` | [2] |
| Byte 4 nibble order (counter vs checksum) conflicts between sources | `unconfirmed` | MS4x wiki, cluster jig (see [../can-reference.md](../can-reference.md)) |
| A third-party 6HP26 gateway relayed 0x130 (IGNITION_KEY) and 0x2FC (LOCKING) to the EGS | `listed` (E65) | [3] |
| House of Torque's E70 6HP28X loom uses only permanent 12 V (10 A), ignition 12 V (5 A), ground and CAN, plus the electronic shifter | `listed` (vendor) | [4] |
| The DDE wakes on KL15-WUP and powers itself through the main relay; KL15 on X20001/12, 15WUP on /13 | `analogy` (N57 EDC17CP09) | [05](05-dde.md) |
| The Tacoma certification ECU drives the ST relay from STAR; the start path runs through the park/neutral switch | `listed` | [5] |
| Tacoma STAR stops after the engine is above 500 rpm for 500 ms | `listed` | [6] |
| Tacoma start requires P/N + brake | `listed` | [7] |

### Manual diagram findings (2026-12-30, `listed`)

- ST relay path: certification ECU STAR (C27-10) > park/neutral switch 4 to 5 > ST relay coil. The ECM only senses (STA 12, NSW 13). Details: [../tacoma-wiring.md](../tacoma-wiring.md).
- E70 DDE: start signal is X20001 pin 7, terminal 15 pin 25, wake-up pin 13. This replaces the N57 analogy (KL15 on pin 12) above and in the layout below.
- E70 starter solenoid is fed straight from CAS with no starter relay shown. Check its current before choosing the relay or the Tacoma AM2 1 30 A fuse.

## Certification ECU needs (research 2026-12-16, see [../gateway-frame-plan.md](../gateway-frame-plan.md))

- The certification ECU compares engine speed on CAN with a **hard-wired NE pulse** from the ECM (ECM NEO to C27-14). B2286 / P0335 set if they disagree; with both missing, cranking stops after about 6 s (press) or runs up to 30 s (press and hold) (`listed`, ttguide). So XIAO #3 (or the gateway) must generate an NE pulse from BMW RPM, and the gateway must send 0x1C4.
- The certification ECU also waits on an ECM "EFI code" exchange. Without the ECM, STAR may be blocked (`unconfirmed`). Not defeated in this build: test A-6 decides between the STAR path and the XIAO #3 start gate.

## Layout (`untested`)

```
Tacoma certification ECU (unchanged, smart key)
   |-- IG1 / IG2 relays (Tacoma side powered as stock)
   |-- IG2 (or IG1) --> [hidden kill switch] --> coil of BMW "KL15" relay
   |                         relay contact (fused) --> DDE KL15, EGS ignition, XIAO nodes, 15WUP line
   |-- STAR (12 V start request) --> [kill switch] --> EGS P/N interlock relay --> BMW starter relay coil
                                                       (closed only in P or N)        |
                                                                                      +--> BMW starter KL50
DDE main relay: DDE-controlled, fed from KL30 (never switched by the kill switch)
Gateway: 0x130 "KL15 on" every 100 ms while the KL15 relay is on (sensed on an input)
         Tacoma 0x1C4 RPM from DDE, so STAR drops out at 500 rpm and the meter works
```

Notes:
- The P/N interlock replaces the AC60 park/neutral switch that used to sit in the Tacoma ST relay path.
- Separate 15WUP relay if the BMW modules must wake before or after KL15. Bench question.
- If the Tacoma certification ECU refuses STAR without the ECM (its data list has an "EFI communication" item), XIAO #3 can sense the start button + brake + valid Tacoma IG state and drive the start path instead. Do not defeat the Toyota system.

## 0x130 sketch (`untested`)

```
every 100 ms while KL15 relay on:
  byte0 = terminal status (KL15 on, per captured template)
  byte1..3 = from a captured template
  byte4 = counter nibble ++ (skip invalid values) + checksum nibble
on KL15 off: send the "off" template for ~1 s, then stop
```

Capture real 0x130 frames from the donor car (or a running E70 with a CAS) before writing this. The layout above is a placeholder.

## Failure modes

KL15 relay fails: engine stops (fail-safe). STAR held too long: starter overrun (Toyota cut-off needs a valid RPM frame). Gateway down: no 0x130; EGS/DDE behaviour unknown, bench test.

## Open questions

- Does the EGS (immobiliser removed) still need 0x130 / 0x2FC?
- Does the DDE need 0x130 to enable injection or only for logging?
- Order and timing of KL15 vs 15WUP.
- Does the Tacoma certification ECU issue STAR with no ECM on the bus?
- Which DDE faults appear with no CAS (start enable, EWS interface) and need masking.

## Bench tests

- [ ] DDE + EGS (immobiliser removed) on the bench: KL30, KL15 relay, 15WUP, PT-CAN, terminated. Record all faults with and without a synthetic 0x130.
- [ ] Engage the starter through the P/N interlock; confirm no crank in R or D.
- [ ] Tacoma side with ECM unplugged: does the button produce STAR?
- [ ] Confirm KL15 drop-out lets the DDE finish its after-run.

## Sources

1. [bimmerforums: 0x130 ignition status every 100 ms](https://www.bimmerforums.com/forum/showthread.php?p=29786285)
2. [Arduino forum: E90 cluster sketch with 0x130](https://forum.arduino.cc/t/car-cluster-bmw-e90-not-working/1256961)
3. [rusefi forum: E65 N73 CAN IDs](https://rusefi.com/forum/viewtopic.php?p=43774)
4. [House of Torque 6HP loom instructions](https://house-of-torque.com/wp-content/uploads/2024/04/6hp-Loom-Instructions-V1.pdf)
5. [ttguide engine does not start](https://www.ttguide.net/engine_does_not_start-914.html)
6. [ttguide certification ECU terminals](https://www.ttguide.net/terminals_of_ecu-903.html)
7. [ttguide smart key system description](https://www.ttguide.net/system_description-1843.html)
