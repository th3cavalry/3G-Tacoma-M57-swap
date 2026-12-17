# 01 Two-bus architecture

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

Two electrically separate CAN buses. The Tacoma bus stays factory, minus the ECM. The BMW PT-CAN is a new linear trunk. The ESP32-CAN-X2 gateway is the only device on both.

**No CAS3, no JBE, no K-CAN** (decided 2026-12-16, see [06](06-power-and-start.md) and [14](14-immobiliser-and-security.md)).

## Findings

| Claim | Status | Source |
|---|---|---|
| E70 PT-CAN is 500 kbit/s, linear two-wire. K-CAN 100 kbit/s, can run single-wire in emergency mode | `listed` | BMW ST605 E70 Voltage Supply and Bus Systems [1] |
| The junction box (JBE) holds the central gateway function (K-CAN <-> PT-CAN); not used in this build | `listed` | [1] |
| PT-CAN terminating resistors sit in the **EMF** (electromechanical parking brake) and the **DSC** | `listed` | [1] |
| Both of those modules are gone in this build, so the trunk has **no termination** unless we add it | `untested` | inference |
| On an E9x, a terminator was also measured at the EKP (fuel pump module) | `analogy` | e90post [2] |
| ESP32-CAN-X2 120 ohm termination jumpers are on by default | `listed` | [3] |
| Tacoma 4WD ECU spec: CANH-CANL 54-69 ohm, battery disconnected | `listed` | ttguide 4WD ECU terminals [4] |
| Max unterminated stub about 0.3 m (ISO 11898 guidance quoted by TI SLOA101B) | `listed` | TI app report |
| Tacoma bus bitrate 500 kbps | `analogy` | opendbc Toyota practice; verify |

## Hardware layout (`untested`)

```
BMW PT-CAN trunk, twisted pair, linear, terminated at BOTH ends:
[120 ohm] -- DDE -- EGS -- XIAO#1 -- XIAO#2 -- CAN-X2 CAN2 [120 ohm jumper ON]
15WUP single wire from the BMW KL15/15WUP relay (page 06) -> DDE, EGS, XIAO#1 (sense), EKP if kept
If the BMW EKP is kept: ohm it first; if it has a terminator, it becomes one trunk end.

Tacoma: CAN-X2 CAN1 tapped at the old ECM harness connector, jumper REMOVED,
unless the ECM turns out to have been an end node (then the jumper replaces it).
```

## Proposed connections

| From | To | Signal | Notes |
|---|---|---|---|
| CAN-X2 JST-PH CAN1 | Tacoma CAN at ECM harness | CANH/CANL | stub under 0.3 m `untested` |
| CAN-X2 JST-PH CAN2 | One end of the BMW trunk | CANH/CANL | 120 ohm jumper on |
| XIAO nodes | PT-CAN | via SN65HVD230 (3.3 V transceiver) | short stubs, no termination on nodes |
| 15WUP relay (page 06) | DDE, EGS | wake | 6HP connector pin 9 = 15WUP `analogy` (E90 6HP pinout) [5] |
| All module grounds | one star point | GND | engine block to frame to body strap |

## Overseas lessons (2026-12-16, see [../overseas-swap-notes.md](../overseas-swap-notes.md))

- The BMW trunk is **three wires**: CAN-H, CAN-L and the 15WUP wake line. The E70 selector only wakes on 15WUP; the DDE takes it on X20001/13 (N57 analogy).
- Gateway rate: a 6HP26 gateway faulted the transmission at a 10 Hz queue rate and ran clean at 200 Hz (E65). Give CAN forwarding its own task, at least at each frame's native cycle time, with real counters and checksums.
- Termination check per bus, power off: 60 ohm leave, 120 ohm add one, open add two. The CAN-X2 jumpers count.

## Gateway vs nodes

- **Gateway:** periodic, cross-bus frames (DSC emulation, Tacoma meter/VSC/A/C frames, torque request).
- **Nodes:** anything with physical I/O or safety timing (shift lock, motor control). A node never depends on the gateway for its own safety logic.

## Why no JBE / K-CAN now

Research showed CAS3 sits on K-CAN and reaches the DDE/EGS through the JBE, so keeping the CAS3 meant keeping the JBE and a private K-CAN stub. With the CAS3 dropped and the immobiliser removed in the DDE and EGS, neither the JBE nor K-CAN is needed. The DDE-side faults for the missing JBE are masked in the calibration (original plan in [modules](../modules.md)). The gateway supplies 0x130 terminal status on PT-CAN if the EGS or DDE want it ([06](06-power-and-start.md)).

## Tacoma side

- The 3rd gen Tacoma has 4 CAN buses joined by a Central Gateway ECU. The ECM, certification ECU, main body ECU and 4WD ECU are on Bus 2 (`listed`, [7]). Tap Bus 2 at the ECM branch.
- A community DBC for the 3rd gen HS-CAN ("DW CAN 01", 500 kbps) now exists. Frame map in [../tacoma-can-map.md](../tacoma-can-map.md).

## Failure modes

Missing terminator (reflections, error frames). Double terminator (40 ohm). Gateway reboot drops DSC frames, so the EGS and DDE log faults; gateway watchdog must recover in under 100 ms. Ground offset between engine and cab.

## Open questions

- Which frames the DDE/EGS still expect from the missing CAS/JBE (0x130, 0x2FC, others), found by bench fault lists.
- Was the Tacoma ECM a terminating node on Bus 2?
- Are all DBC frames present on Bus 2, or only on the OBD-side bus?

## Bench tests

- [ ] Ohm both buses powered down: target about 60 ohm (Tacoma 54-69 ohm).
- [ ] Scope CANH/CANL edges.
- [ ] CAN-X2 listen-only sweep at 500/250/100 kbps on each bus; count error frames.
- [ ] Toggle 15WUP; confirm each BMW module starts transmitting.
- [ ] DDE + EGS (immobiliser removed) alone on the trunk; record every fault; add synthetic 0x130 and compare.
- [ ] Pull gateway power mid-run; log which modules fault.

## Sources

1. [BMW ST605 E70 Voltage Supply and Bus Systems (xoutpost)](https://www.xoutpost.com/pdf/e70/03a_E70%20Voltage%20Supply%20and%20Bus.pdf)
2. [e90post PT-CAN termination thread](https://www.e90post.com/forums/showthread.php?t=1789810&page=2)
3. [CircuitPython: Autosport Labs ESP32-CAN-X2](https://circuitpython.org/board/autosportlabs_esp32_can_x2/)
4. [ttguide Tacoma 4WD ECU terminals](https://www.ttguide.net/terminals-of-ecu-1470.html)
5. [1addicts 6HP pinout (8HP retrofit thread)](https://1addicts.com/forums/showthread.php?t=2188085)
6. [BMW ST605 E70 Car Access System 3](https://ia600902.us.archive.org/26/items/BMWTechnicalTrainingDocuments/ST605%20E70%20Complete%20Vehicle/03b_E70%20Car%20Access%20System%203.pdf)
7. [ttguide Tacoma CAN system diagram](https://www.ttguide.net/system_diagram-1502.html)
