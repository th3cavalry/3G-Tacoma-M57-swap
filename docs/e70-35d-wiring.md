# E70 X5 35d (2011) wiring: transmission, shifter, transfer box

**Status: `listed`.** Written in our own words from BMW wiring diagrams. Not checked on the donor car or any physical part. Diagrams are not stored here.

## Transmission plug X8532 (M57)

The [gear selector page](https://charm.li/BMW/2011/X5%20xDrive%2035d%20%28E70%29%20L6-3.0L%20DSL%20Turbo%20%28M57Y%29/Repair%20and%20Diagnosis/Diagrams/Electrical%20Diagrams/Automatic%20Transmission%2FTransaxle/Transmission%20Management%206HPTU/Gear%20Selector%20Switch/) branches by engine: **M57 uses X8532**, while N52/N54 use X8500. Pins are from the [mechatronics page](https://charm.li/BMW/2011/X5%20xDrive%2035d%20%28E70%29%20L6-3.0L%20DSL%20Turbo%20%28M57Y%29/Repair%20and%20Diagnosis/Diagrams/Electrical%20Diagrams/Automatic%20Transmission%2FTransaxle/Transmission%20Management%206HPTU/Mechatronics/). Colours are at the transmission side (SW black, GE yellow, GN green, BL blue, RT red, BR brown, VI violet, WS white).

| Pin | Colour | Signal | Goes to |
|---|---|---|---|
| 2 | GE | PT-CAN low | PT-CAN |
| 3 | WS | BUS_PA (function not confirmed) | Car access system X13376 pin 30 without comfort access; X10134 with it |
| 6 | SW | PT-CAN high | PT-CAN |
| 8 | BL | **LIN** | Gear selector X511 pin 2 |
| 9 | GN | Wake-up (15WUP) | X10547 |
| 10 | VI | Park/neutral | Car access system X13376 pin 41 |
| 13 | BR | Ground | Ground distribution |
| 14 | RT | Terminal 30G supply | Junction box fuse F13, 15 A |
| 16 | BR | Ground | Ground distribution |

Other pins are not on the two pages read.

## Gear selector X511 (M57)

From the [gear selector page](https://charm.li/BMW/2011/X5%20xDrive%2035d%20%28E70%29%20L6-3.0L%20DSL%20Turbo%20%28M57Y%29/Repair%20and%20Diagnosis/Diagrams/Electrical%20Diagrams/Automatic%20Transmission%2FTransaxle/Transmission%20Management%206HPTU/Gear%20Selector%20Switch/).

| Pin | Colour | Signal |
|---|---|---|
| 1 | RT/GE | Terminal 30G, junction box fuse F15, 10 A |
| 2 | WS | LIN to the transmission (X8532 pin 8) |
| 3 | RT | PT-CAN low |
| 4 | BL/RT | PT-CAN high |
| 5 | GN/RT | Wake-up (15WUP) |
| 6 | BR | Ground |

## Transfer box control unit, connector X8603

From the [VTG transmission control page](https://charm.li/BMW/2011/X5%20xDrive%2035d%20%28E70%29%20L6-3.0L%20DSL%20Turbo%20%28M57Y%29/Repair%20and%20Diagnosis/Diagrams/Electrical%20Diagrams/Transfer%20Case/VTG%20Transmission%20Control/). Colours are at the module side.

| Pin | Colour | Signal |
|---|---|---|
| 1 | RT | Terminal 30, rear power distribution box fuse F92, 25 A |
| 2 | BR | Ground |
| 3 | GE/GN | Wake-up (15WUP) |
| 6 | SW/BL | PT-CAN high |
| 7 | GE | PT-CAN low |
| 8 | RT | Terminal 30G, fuse F125, 5 A |

## Transfer case actuator (2008 petrol X5 diagram, not the 35d)

From a 2008 X5 4.8i wiring diagram, where the control unit's power connector is called X10594 and has the same pin functions as X8603 above. The actuator connector there is X80003. Sensor pin functions are not labelled.

| Module X80003 pin | Colour | Goes to |
|---|---|---|
| 1 | YEL | Classification resistor pin 1 |
| 2 | BLK | Actuator sensor, pin 4 |
| 3 | BRN | Motor, actuator pin 8 |
| 4 | RED | Motor, actuator pin 1 |
| 5 | BRN | Actuator sensor pin 7 and classification resistor pin 2 (spliced) |
| 6 | VIO | Actuator sensor, pin 3 |
| 7 | RED/WHT | Actuator sensor, pin 6 |
| 8 | BLU | Actuator sensor, pin 5 |

## Service data (check against BMW TIS before use)

From an aftermarket 2009-2010 X3/X5 manual section covering the M57T2.

| Item | Value |
|---|---|
| Automatic transmission fluid | BMW 83 22 0 142 516 (Shell M-1375.4) |
| Transfer case fluid | BMW 83 22 0 397 244, or TF0870 |
| Flywheel bolts | 90 ft-lb |
| Rod bearing bolts | 15 ft-lb, then 70 degrees |
| Crankshaft damper bolts | 30 ft-lb, then 120 degrees |
| Intake manifold | M6x42: 71 in-lb; M7: 10 ft-lb |
| Exhaust manifold | 7 ft-lb, then 10 ft-lb |
