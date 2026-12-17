# 03 Wheel and vehicle speed

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

Get wheel and vehicle speed to every consumer without touching the wheel-speed sensors.

## Findings

| Claim | Status | Source |
|---|---|---|
| The skid control ECU has a power-supply (+) and a signal (-) terminal per wheel, e.g. S1-3 FR+, S1-17 FR- | `listed` (pin names) | [1] |
| That pattern means two-wire active sensors | `untested` | inference |
| Test mode checks straight-ahead and reverse signal inputs, so the sensors may be direction-capable | `listed` | [2] |
| The front tone ring is built into the hub bearing assembly. Tooth count not found | `listed` | [3] |
| The skid control ECU makes the vehicle speed signal on S1-12 (SP1); the meter re-outputs it to other ECUs | `listed` | [1][4] |
| The speedometer itself is driven over CAN from the skid control ECU | `listed` | [5] |
| The ECM only *received* speed (E13-24 SPD) from the meter; nothing to reproduce | `listed` | [6] |

Update 2026-12-16: the skid ECU sends wheel speed to the meter by serial communication, not CAN, and sends wheel speed, vehicle speed and a status flag to the 4WD ECU over CAN ([ttguide VSC diagram](https://www.ttguide.net/system-diagram-617.html), [4WD diagram](https://www.ttguide.net/system-diagram-1466.html)). The Tacoma DBC confirms 0x0AA wheel speeds and 0x0B4 speed, plus 0x232 per-wheel pulse counters ([../tacoma-can-map.md](../tacoma-can-map.md)).

This corrects [how-it-works](../how-it-works.md) section 6, which assumed the ECM supplied SP1.

## Baseline

- **Use Toyota CAN wheel-speed data only. Do not tap the sensors.** Active sensors are current-modulated; splitting them risks ABS faults (`untested`).
- SP1 and the meter's speed output stay factory.

## Consumers

| Consumer | Gets speed from |
|---|---|
| EGS | synthetic 0x0CE / 0x1A0 from the gateway ([02](02-toyota-abs-to-bmw.md)) |
| DDE | 0x1A0 (avoids fault 3F62) |
| Transfer-case node | same data on PT-CAN, or a private gateway frame |
| 6HP28 | its own internal speed sensors for shift control (`untested`) |
| T-Beam | GPS speed, used only as a reference |

## Bench tests

- [ ] Log the Toyota wheel-speed frame at a known GPS speed (T-Beam) to confirm the scale.
- [ ] Roll in reverse; check for a direction bit.

## Sources

1. [ttguide skid control ECU terminals](https://www.ttguide.net/terminals-of-ecu-541.html)
2. [ttguide skid control test mode](https://www.ttguide.net/test-mode-procedure-621.html)
3. [ttguide front speed sensor DTC page](https://www.ttguide.net/low-output-signal-of-front-speed-sensor-rh-test-mode-dtc-c1271-c1272-c1401-c1402-563.html)
4. [ttguide speed signal circuit](https://www.ttguide.net/speed_signal_circuit-2093.html)
5. [ttguide vehicle speed signal, radio to meter](https://www.ttguide.net/vehicle_speed_signal_circuit_between_radio_receiver_and_combination_meter-366.html)
6. [ttguide ECM terminals](https://www.ttguide.net/terminals-of-ecm-1382.html)
