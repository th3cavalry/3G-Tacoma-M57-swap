# 01 Two-bus architecture

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

Two electrically separate CAN buses. The Tacoma bus stays factory, minus the ECM. The BMW PT-CAN is a new linear trunk. The ESP32-CAN-X2 gateway is the only device on both.

## Findings

| Claim | Status | Source |
|---|---|---|
| E70 PT-CAN is 500 kbit/s, linear two-wire. K-CAN 100 kbit/s, can run single-wire in emergency mode | `listed` | BMW ST605 E70 Voltage Supply and Bus Systems [1] |
| The junction box (JBE) holds the central gateway function (K-CAN <-> PT-CAN) | `listed` | [1] |
| On unlock, the CAS activates the K-CAN and the PT-CAN | `listed` | [1] |
| On the N52 petrol E70, a K-bus links CAS with DME and EGS | `listed` | [1] |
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
[120 ohm] -- DDE -- EGS -- JBE (kept, see below) -- XIAO#1 -- XIAO#2 -- CAN-X2 CAN2 [120 ohm jumper ON]
15WUP single wire from CAS3 -> DDE, EGS, XIAO#1 (sense), VGSG if kept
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
| CAS3 15WUP | DDE, EGS | wake | 6HP connector pin 9 = 15WUP `analogy` (E90 6HP pinout) [5] |
| All module grounds | one star point | GND | engine block to frame to body strap |

## Overseas lessons (2026-12-16, see [../overseas-swap-notes.md](../overseas-swap-notes.md))

- The BMW trunk is **three wires**: CAN-H, CAN-L and the 15WUP wake line. The E70 selector only wakes on 15WUP; the DDE takes it on X20001/13 (N57 analogy).
- Gateway rate: a 6HP26 gateway faulted the transmission at a 10 Hz queue rate and ran clean at 200 Hz (E65). Give CAN forwarding its own task, at least at each frame's native cycle time, with real counters and checksums.
- Termination check per bus, power off: 60 ohm leave, 120 ohm add one, open add two. The CAN-X2 jumpers count.

## Gateway vs nodes

- **Gateway:** periodic, cross-bus frames (DSC emulation, Tacoma meter/VSC/A/C frames, torque request).
- **Nodes:** anything with physical I/O or safety timing (shift lock, motor control). A node never depends on the gateway for its own safety logic.

## JBE / K-CAN: updated baseline

Targeted research (2026-12-16) found:
- BMW's E70 CAS3 training document says CAS3 is integrated in the network **via the K-CAN**, uses a single-wire CAS-bus (CAS pin 30, K-bus protocol), and reaches the PT-CAN-only engine electronics **through the junction box (JBE) gateway** (`listed`, [6]).
- E70 retrofit instructions show CAS3 connector X13376 pins 26/35 as K-CAN; no PT-CAN pin on CAS3 (`listed` E70 / `analogy` E9x, see [06](06-cas3.md)).
- No report was found of a DDE + EGS + CAS3 setup running without the JBE.
- The ESP32-CAN-X2 has only two CAN controllers (Tacoma + PT-CAN), so it cannot also cover K-CAN.

**New baseline (`untested`): keep the JBE.** CAS3 + JBE on a short private K-CAN stub (100 kbps); the JBE's PT-CAN side joins the BMW trunk. The gateway never touches K-CAN or any CAS/EGS enable traffic. This replaces the old "disable JBE" plan in [modules](../modules.md). Whether the JBE also needs other K-CAN partners (cluster, footwell module) to stay quiet is a bench question.

```
private K-CAN (100 kbps):  CAS3 ---- JBE
                                      |
BMW PT-CAN trunk:  [120] DDE -- EGS -- JBE -- XIAO#1 -- XIAO#2 -- CAN-X2 CAN2 [120]
```

## Tacoma side

- The 3rd gen Tacoma has 4 CAN buses joined by a Central Gateway ECU. The ECM, certification ECU, main body ECU and 4WD ECU are on Bus 2 (`listed`, [7]). Tap Bus 2 at the ECM branch.
- A community DBC for the 3rd gen HS-CAN ("DW CAN 01", 500 kbps) now exists. Frame map in [../tacoma-can-map.md](../tacoma-can-map.md).

## Failure modes

Missing terminator (reflections, error frames). Double terminator (40 ohm). Gateway reboot drops DSC frames, so the EGS and DDE log faults; gateway watchdog must recover in under 100 ms. Ground offset between engine and cab.

## Open questions

- Confirm on the donor harness (ohmmeter) that CAS3 has no PT-CAN wires.
- What else the JBE needs on K-CAN to stay quiet.
- Was the Tacoma ECM a terminating node on Bus 2?
- Are all DBC frames present on Bus 2, or only on the OBD-side bus?

## Bench tests

- [ ] Ohm both buses powered down: target about 60 ohm (Tacoma 54-69 ohm).
- [ ] Scope CANH/CANL edges.
- [ ] CAN-X2 listen-only sweep at 500/250/100 kbps on each bus; count error frames.
- [ ] Toggle 15WUP; confirm each BMW module starts transmitting.
- [ ] CAS3 + DDE + EGS with JBE, then without; record every fault difference.
- [ ] Pull gateway power mid-run; log which modules fault.

## Sources

1. [BMW ST605 E70 Voltage Supply and Bus Systems (xoutpost)](https://www.xoutpost.com/pdf/e70/03a_E70%20Voltage%20Supply%20and%20Bus.pdf)
2. [e90post PT-CAN termination thread](https://www.e90post.com/forums/showthread.php?t=1789810&page=2)
3. [CircuitPython: Autosport Labs ESP32-CAN-X2](https://circuitpython.org/board/autosportlabs_esp32_can_x2/)
4. [ttguide Tacoma 4WD ECU terminals](https://www.ttguide.net/terminals-of-ecu-1470.html)
5. [1addicts 6HP pinout (8HP retrofit thread)](https://1addicts.com/forums/showthread.php?t=2188085)
6. [BMW ST605 E70 Car Access System 3](https://ia600902.us.archive.org/26/items/BMWTechnicalTrainingDocuments/ST605%20E70%20Complete%20Vehicle/03b_E70%20Car%20Access%20System%203.pdf)
7. [ttguide Tacoma CAN system diagram](https://www.ttguide.net/system_diagram-1502.html)
