# Plug X8500, 16-pin black, "Component connector Transmission control"

Pin assignments for connector X8500 as printed in a BMW wiring-diagram connector overview, transcribed by hand from a screenshot. The screenshot does not name the component the plug belongs to. The contents (Steptronic up/down switch, shift lock, gear indicator lighting, shift paddles, parked-position signal) read like the selector lever / gear selector switch plug, but that is my reading, not something the source states. Confirm which module X8500 is, and which car it is from, before relying on it.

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

These are observations, not tested behaviour.

- **PT-CAN is on this plug.** Pins 2 and 6 are PT-CAN low and high. No LIN pin is listed. The House of Torque shifter plug for the 6HP28 (see [6hp28-plug-wiring-hot.md](6hp28-plug-wiring-hot.md)) has a LIN wire to the transmission. So this is probably a different plug on a different part, or a different generation of the arrangement. Do not merge the two pin lists.
- **Inputs a replacement shifter node would see or need to provide:** a terminal 15 wake-up (pin 9), a terminal 30G supply (pin 14, from fuse F1), a parked-position signal that the source says comes from the car access system (pin 10), and the up/down paddle and Steptronic signals (pins 4, 5, 12). Whether any of these are read by the transmission controller, or only by the selector itself, is not stated.
- **Parked-position input comes from the car access system.** Our build does not use the CAS, so whatever the selector expects on pin 10 has to be supplied some other way if this plug is in use. How the original arrangement behaves without it is untested.
- **Shift lock outputs (pins 7 and 11)** drive the selector lever lock. A Toyota shifter has its own interlock, so these may simply stay unused.

## Source

BMW wiring diagram, plug connector overview and pin assignments for X8500, screenshot supplied by the repo owner, Dec 2026. Component name and car not shown in the screenshot.
