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
[120 ohm] -- DDE -- EGS -- (JBE, bench phase) -- XIAO#1 -- XIAO#2 -- CAN-X2 CAN2 [120 ohm jumper ON]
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

## Gateway vs nodes

- **Gateway:** periodic, cross-bus frames (DSC emulation, Tacoma meter/VSC/A/C frames, torque request).
- **Nodes:** anything with physical I/O or safety timing (shift lock, motor control). A node never depends on the gateway for its own safety logic.

## JBE / K-CAN question

The genuine CAS3 stays, and it sends coded data to the transmission after terminal 15 is on (see [06](06-cas3.md)). If that traffic, or 0x130 terminal status, only reaches PT-CAN through the JBE, the JBE must stay. That works against the current plan to disable the JBE. The BMW document also shows a direct CAS line to DME and EGS on the N52 car; whether the diesel E70 has the same line is open.

Options:
- **(a) Baseline:** keep a JBE powered on the bench harness so CAS-to-EGS traffic is factory-identical. Then test whether the truck can run without it.
- (b) If the JBE must stay in the truck, mount it in the cab, and mask or satisfy what it expects in the DDE as already planned.

## Failure modes

Missing terminator (reflections, error frames). Double terminator (40 ohm). Gateway reboot drops DSC frames, so the EGS and DDE log faults; gateway watchdog must recover in under 100 ms. Ground offset between engine and cab.

## Open questions

- Does CAS3 have a PT-CAN or dedicated CAS-bus connection on the diesel E70, or only K-CAN through the JBE?
- Was the Tacoma ECM a terminating node?
- Tacoma bitrate.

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
