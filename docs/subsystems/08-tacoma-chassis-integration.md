# 08 Tacoma chassis integration

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

Replace everything the removed 2GR ECM did for the rest of the truck, and fit the BMW harness into the Tacoma cleanly.

## What the ECM provided, and the replacement

| ECM function | Path in the stock truck | Replacement | Status / source |
|---|---|---|---|
| Tach, coolant gauge, fuel economy | CAN to meter | gateway frames | `listed` [1][2] |
| Engine speed to A/C amplifier (compressor lock check) | **CAN** | gateway frame | `listed` [3]. Corrects [how-it-works](../how-it-works.md) section 6, which assumed a 0-12 V wire. Verify on the truck |
| A/C request in, idle-up | CAN from A/C amp | gateway forwards to DDE | see [13](13-air-conditioning.md) |
| Shift position (P/R/N/D) | CAN to meter, 4WD ECU, camera | gateway from EGS data | `listed` [4] |
| Engine data to skid control ECU | CAN | gateway ([02](02-toyota-abs-to-bmw.md)) | `listed` |
| SP1 / speedometer | skid ECU, not ECM | nothing to do | `listed` ([03](03-wheel-speed.md)) |
| Stop lamp inputs STP (E13-16), ST1- (E13-15) | hard wire | reuse at the ECM connector for the brake chain ([09](09-brake-pedal.md)) | `listed` [5] |
| Speed pulse in (E13-24 SPD) | from meter | unused | `listed` |
| Starter | smart key STAR -> ST relay (through AC60 park/neutral switch) | STAR -> EGS P/N interlock relay -> BMW starter relay ([06](06-power-and-start.md)) | `untested` |
| Ignition for BMW side | (n/a) | Tacoma IG -> kill switch -> BMW KL15/15WUP relay ([06](06-power-and-start.md), [14](14-immobiliser-and-security.md)) | `untested` |
| MIL | CAN to meter | gateway maps DDE fault state to MIL | `untested` |

## Harness practice (`untested`)

- Use the old ECM connector bracket as the **interface point**. The Toyota harness already lands STP, ST1-, CAN, IG and ST there.
- Build a pigtail from the Toyota ECM connectors into one sealed bulkhead (e.g. Deutsch DT/DTM).
- Separate BMW fuse/relay box: KL30 main, DDE main relay, KL30G (EGS), glow plugs, fans, EKP.
- Mount the gateway and XIAO nodes in one sealed box in the cab. DDE and EGS where BMW mounted them, or in cool airflow.
- One heavy ground strap engine <-> frame <-> body; star point for module grounds.
- Keep CAN twisted and away from glow plug and injector wiring.
- Label every wire with source, destination and doc page.

## Open questions

- Which Tacoma modules set faults with the ECM gone, beyond the meter and skid ECU (smart key, 4WD ECU, A/C, camera)?
- Exact Tacoma frames for RPM, coolant, MIL and shift position (needs the CAN log with the ECM running).

## Bench tests

- [ ] CAN log with the 2GR ECM running (see README step 0).
- [ ] Unplug the ECM (truck still intact), read codes in every Toyota module; list what each wants.
- [ ] Ohm the ECM connector pins for STP, ST1-, CAN, IG, ST before building the pigtail.

## Sources

1. [ttguide tachometer malfunction](https://www.ttguide.net/tachometer-malfunction-2088.html)
2. [ttguide meter system description](https://www.ttguide.net/system-description-2071.html)
3. [ttguide compressor lock sensor circuit B1422](https://www.ttguide.net/compressor-lock-sensor-circuit-b1422-1692.html)
4. [ttguide 4WD system diagram](https://www.ttguide.net/system-diagram-1466.html)
5. [ttguide cruise ECM terminals](https://www.ttguide.net/terminals_of_ecu-1126.html)
