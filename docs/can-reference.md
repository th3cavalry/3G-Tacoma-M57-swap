# CAN reference

Collected from earlier project work and community reverse engineering. Treat every ID as `dbc` or `listed` until it is seen on our own bus. Frames below come from E6x/E8x/E9x research; the E70 X5 shares the core set but is not identical.

## Buses

| Bus | Speed | Notes |
|---|---|---|
| BMW PT-CAN (E70) | 500 kbps (unverified for this car) | Where the DDE and EGS talk. This becomes our BMW trunk |
| BMW K-CAN (E9x) | 100 kbit/s | Fault-tolerant physical layer. Needs a compatible transceiver. Plain CAN chips can sometimes survive short, simple jobs with periodic errors |
| Tacoma CAN | 500 kbps (unverified) | Stays unchanged |

The donor's gateway (JBE) repeats several message IDs between buses.

The ESP32-CAN-X2 has one controller in the ESP32-S3 itself (TWAI) and a second MCP2515 on SPI, so any library must drive both.

## BMW frames that matter for this build

| ID | Content | Period | Source module | Notes |
|---|---|---|---|---|
| 0x0A8 | Torque, brake and clutch status | 10 ms | DME/DDE | |
| 0x0A9 | Torque 2 | 10 ms | DME/DDE | |
| 0x0AA | Engine RPM and throttle/pedal | 10 ms | DME/DDE | One E9x implementation sends RPM multiplied by 4 across bytes 4 and 5 |
| 0x0B5 | Torque demand 2 (transmission) | - | EGS | Mechatronic frame |
| 0x0B6 | Torque demand (traction-control cut) | 20 ms | DSC | Gateway must build it from Toyota VSC for factory-like engine cut |
| 0x0BA | Transmission data | - | EGS | |
| 0x0C4 | Steering wheel data | - | SZL | |
| 0x0CE | Wheel speeds | - | DSC | Gateway builds from Toyota ABS |
| 0x130 | Ignition key / terminal status | 100 ms | CAS | Has a counter and checksum in byte 4. Replaying a fixed frame does not work |
| 0x192 | Gear selector (E65) | - | GWS | |
| 0x194 | Cruise control stalk | - | SZL | DDE fault 4C03 |
| 0x19E | DSC status | - | DSC | |
| 0x1A0 | Vehicle speed | - | DSC | Some sources list 0x1A6 for speed |
| 0x1A2 | Gearbox data 2 | - | EGS | |
| 0x1B4 | Cluster status | - | KOMBI | DDE fault 4992 |
| 0x1B5 | A/C heat flow / load torque | - | IHKA via JBE | DDE fault 4BF3 |
| 0x1D0 | Coolant temperature, intake air pressure | - | DME/DDE | |
| 0x1D2 | Transmission display | - | EGS | |
| 0x1D6 | Steering wheel buttons | - | SZL | |
| 0x2FC | Locking | - | CAS/JBE | |
| 0x304 | Gear status | - | EGS | |
| 0x308 | MSA (start/stop) | - | DME/DDE | |
| 0x332 | Dash on | - | - | |
| 0x335 | Fuel pump status | - | EKP | DDE fault 49B8 |
| 0x3B4 | Battery voltage | - | - | Also a candidate for the DME-to-cluster warning-light path |
| 0x492 | ECU network management (DME) | - | DME/DDE | |
| 0x498, 0x598 | EGS network and service | - | EGS | |

## Tacoma side

Not captured yet. Known leads only:

- 0x3BC may carry the gear indication for the cluster (unconfirmed).
- Need frames for: engine speed, coolant temperature, MIL, throttle/pedal, ignition state, torque, and the traction-control cut request.
- Need to confirm the Toyota checksum/counter on each (the gateway firmware has a built-in Toyota checksum option to try first).

## Reference: driving an E9x cluster from a bench

The stock BMW cluster is not used in this build (the Tacoma cluster stays), but the bench notes are handy when testing the BMW modules:

- A bare cluster needs 12 V (pin 9) and ground (pin 18) per one forum report, and does not have its own terminal-15 wake line.
- It needs the ignition frame 0x130 sent every 100 ms, with a valid counter, before it wakes.
- The CAS in a bench setup from Europe may need an ELV emulator.

## Not yet known

- Class-byte meanings in the DDE fault table.
- Names of the other ~1,200 fault codes.
- Which Tacoma frames the cluster and ABS/VSC need from the ECM, and how often.
- Diesel-specific frames and warnings (glow lamp, DPF and similar) for the DDE.
