# Plug X8500, 16-pin black round connector on the transmission

> **Likely not the M57 plug.** The 2011 35d wiring diagram names the M57 transmission plug **X8532** and puts LIN on pin 8 and BUS_PA on pin 3. It uses the name X8500 for N52/N54. See [e70-35d-wiring.md](e70-35d-wiring.md), and check the tag on the donor harness.

Pin assignments for connector X8500, "Component connector Transmission control", as printed in a BMW wiring-diagram connector overview. This is the round 16-pin plug that fits on the 6HP28 transmission (per the repo owner). Transcribed by hand from a screenshot. The screenshot does not state the car; it is assumed to be the E70 donor's transmission.

**Status: `listed`.** Transcribed from BMW diagram text. Not checked on a physical part.

Signal-type letters as printed: **E** = input, **A** = output, **M** = ground, **E/A** = bidirectional.

| Pin | Type | Description | Connection / measuring notes |
|---|---|---|---|
| 1 | M | Ground, shift indicator lighting | Gear indicator lighting |
| 2 | E/A | Signal PT-CAN low | CAN bus connector |
| 3 | -- | Not used | |
| 4 | E | Signal, Steptronic downshift | Steptronic switch |
| 5 | E | Signal, Steptronic upshift | Steptronic switch |
| 6 | E/A | Signal PT-CAN high | CAN bus connector |
| 7 | A | Shift lock selector lever lock, positive | Shift lock selector lever lock |
| 8 | -- | Not used | |
| 9 | E | Wake-up signal, terminal 15 | Connector, terminal 15 wake-up signal |
| 10 | E | Signal, parked position | Car access system |
| 11 | A | Shift lock selector lever lock, negative | Shift lock selector lever lock |
| 12 | E | Signal, gearshift paddles | Junction box, electronics |
| 13 | M | Ground | Ground connector |
| 14 | E | Supply, terminal 30G | Fuse F1 |
| 15 | E | Signal, selector lever interlock sensor | Gear indicator lighting |
| 16 | M | Ground | Ground connector |

The screenshot also shows the connector face drawn as a round plug with the pins numbered 1 to 16. The drawing is not reproduced here.

## Readings that matter for our plan

Observations from the table, not tested behaviour.

- **This is the plug the transmission controller itself needs satisfied.** Whatever replaces the BMW car side has to give it PT-CAN (pins 2 and 6), a terminal 15 wake-up (pin 9), a terminal 30G supply from fuse F1 (pin 14) and grounds (13 and 16; pin 1 is ground for the gear indicator lighting).
- **The shifter inputs may be hardwired here, not only on CAN.** Steptronic up and down (pins 4, 5), paddles (pin 12), parked position (pin 10) and the selector lever interlock sensor (pin 15) are listed as inputs on this plug. Our plan was an ESP32 sending shifter messages over CAN. If the transmission also reads these pins, the ESP32 may need to drive them as well, or the transmission may raise a fault without them. Untested; the first thing to settle on the bench or from a donor log.
- **Parked-position input comes from the car access system.** The source says pin 10 comes from the CAS. Our build has no CAS, so this input needs another source. How the transmission behaves without it is not known.
- **Shift lock outputs (pins 7 and 11)** are outputs from the transmission controller that drive the selector lever lock. A Toyota shifter has its own interlock, so these may stay unconnected. The transmission may still check for the load; unknown.
- **No LIN pin in this table** (but see the note at the top: the M57 diagram has LIN on pin 8). The House of Torque notes ([6hp28-plug-wiring-hot.md](6hp28-plug-wiring-hot.md)) list a LIN wire between the shifter and the transmission on their 12-pin engine-bay plug. How that 12-pin plug maps onto this 16-pin one is not known. Do not merge the two pin lists.

## Source

BMW wiring diagram, plug connector overview and pin assignments for X8500, screenshot supplied by the repo owner, Dec 2026. Plug location (on the transmission) stated by the repo owner.
