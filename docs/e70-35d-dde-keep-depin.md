# E70 35d wire colours and keep / depin draft

Donor: 2011 X5 35d (E70). **Status: `listed`.** Read from LEMON manual diagrams on 2026-12-30, written in our own words. Not checked on any physical part. Diagrams are not stored here.

 Pin data came from a condensed reading of the LEMON manual connector pages. Check each pin against the source page and your harness before cutting. Wire colors are read from the manual's wiring diagrams. A "?" means I saw no wire for that pin. Stripe colors are small on the scans, so match them against the harness.

Status key:
- **Keep**: engine still needs it
- **Depin?**: hardware is removed. Confirm the tune is not reading it first
- **Source**: fed by the X5 chassis, so it needs a replacement feed or a decision
- **Check**: not decided

## DDE X20001 (40 pins, chassis side)

| Pin | Wire | Signal | Status |
|---|---|---|---|
| 1 | BLU/BRN | CAN high, NOx sensor after SCR | Depin? |
| 2 | BRN/WHT | Radiator shutter drive | Check |
| 3 | BLU/RED | Brake light switch in | Source |
| 7 | BLK | Start signal from CAS | Source |
| 9 | BLU/BLK | CAN low, NOx sensor | Depin? |
| 10 | BLK/GRN | Fan signal. Connector page calls it the cut-out relay; the diagrams disagree with that | Keep if using BMW fan |
| 11 | BRN/GRY or BLU/GRY | Brake light test signal in | Source |
| 13 | GRN/RED | Terminal 15 wake-up (via X10547) | Source |
| 16 | BLK | TD signal to OBD-II socket | Check |
| 17 | WHT/GRY | Fuel heater diagnosis | Check |
| 18 | BRN/GRN | Pedal ground | Source (pedal) |
| 19 | RED | PT-CAN low | Keep (gateway bus) |
| 20 | BLU/RED | PT-CAN high | Keep (gateway bus) |
| 23 | BRN | Pedal ground | Source (pedal) |
| 24 | WHT | Electric auxiliary heater | Check |
| 25 | GRN/BLU | Terminal 15 from CAS | Source |
| 27 | BRN | Crankcase breather heater | Keep |
| 28 | WHT | Pedal signal | Source (pedal) |
| 29 | WHT/GRN | Pedal signal | Source (pedal) |
| 32 | BLU/WHT | SCR load relay | Depin? |
| 33 | BRN/WHT | Fan relay, per A/C and engine performance diagrams. Connector page wrongly lists it unused | Keep if using BMW fan |
| 35 | GRY | Battery sensor (BSD), from the sensor on the battery | Check (keep or drop the BMW sensor) |
| 36 | WHT | Bus signal via X10134 | Check (identify first) |
| 38 | YEL | Pedal supply | Source (pedal) |
| 39 | YEL/GRN | Pedal supply | Source (pedal) |
| 40 | BRN/ORG | E-box fan | Check |

Listed as unused: 4, 5, 6, 8, 12, 14, 15, 21, 22, 26, 30, 31, 34, 37

## DDE X20002 (power and ground, from engine performance sheet 4)

| Pin | Wire | Function | Status |
|---|---|---|---|
| 2 | WHT/BLU or BRN | DDE main relay coil control (relay pin 4) | Keep |
| 3, 5, 7 | BRN | Ground, X2042 | Keep |
| 4, 6, 8 | RED/BLU | Supply from fuse 3 (30 A), engine electronics fuse carrier | Keep |

Pin 1 empty.

**DDE main relay:** pin 6 (coil feed) and pin 1 from fuse F176 (80 A, rear fuse box), pin 4 to DDE X20002 pin 2, pin 2 output (RED/WHT) to the engine electronics fuse carrier X8582 pin 1. Sheet 4 labels fuse 3 "hot at all times", so meter it on the donor's fuse carrier before assuming it is switched or unswitched.

## PT-CAN members (computer data lines diagrams)

DDE (X20001 pins 19 low, 20 high), transmission (X8532 pins 2, 6), transfer case (X8603 pins 6, 7), DSC, gear selector switch, fuel pump module (EKPS), junction box electronics, plus chassis modules you are dropping (dynamic drive, active steering, parking brake, ICM, rear axle torque, vertical dynamics).

The diagrams draw no terminating resistors. With power off, measure across CAN high and low: about 60 ohms means two terminators are present, about 120 means one.

Diagrams: https://lemon-manuals.la/images25/VA361135/ to VA361140 (engine), VA362110 to VA362112 (data lines)

## DDE X20008

| Pin | Wire | Signal | Status |
|---|---|---|---|
| 5-7 | BLK, BLU/GRY, BRN/GRN | SCR delivery module pressure sensor | Depin? |
| 8-9 | YEL/WHT, BRN/VIO | Temp sensor before SCR cat | Check (your one EGT?) |
| 10 | BLK/WHT | Active tank temp sensor | Depin? |
| 14-15 | BRN/WHT, VIO/WHT | Glow module ground and LIN | Keep |
| 17 | VIO | Alternator (BSD) | Keep |
| 18 | VIO/BRN | Oil condition sensor (BSD) | Keep |
| 19-21 | BLK/RED, BLU/RED, BRN/RED | Crankshaft sensor | Keep |
| 22-24 | YEL/BLK, GRY/BLK, BRN/BLK | Air mass sensor | Keep |
| 25, 26, 28 | VIO/BLU, VIO/RED, ? | Tank heater power switch diagnosis | Depin? |
| 29 | BLK/GRY | Oil pressure switch | Keep |
| 33-37 | WHT/YEL, GRY/BRN, BRN, GRY/BLU, BLK/YEL | O2 sensor before cat | Keep |
| 41 | GRY | Throttle valve | Keep |
| 44, 53 | YEL/BLU, BRN/YEL | Temp sensor after HP-EGR cooler | Depin? |
| 45-48 | YEL/RED, BRN/RED, BLU/BLK, YEL/GRN | Fuel pressure/temp sensor | Keep |
| 49-50 | BRN/WHT, BLK/WHT | Charge air temp | Keep |
| 51 | WHT | LP-EGR valve | Depin? |
| 52 | WHT/YEL | EGR cooler bypass solenoid | Depin? |
| 54-56 | BLU/GRN, BLK/BLU, BRN/BLU | Boost pressure sensor | Keep |
| 57-59 | BRN/GRN, BLK, BLU/BRN | EGR actuator (ground, signal, supply) | Depin? |

## DDE X20009 (54 pins)

| Pin | Wire | Signal | Status |
|---|---|---|---|
| 1 | WHT/BLK | Rail pressure control valve | Keep |
| 2 | WHT/VIO | Volume control valve | Keep |
| 3-4 | GRY/GRN, WHT/YEL | EGR actuator drive | Depin? |
| 6-7 | BLU, BRN/VIO | LP-EGR position sensor supply and ground | Depin? |
| 8-9 | YEL/BLU, BRN/YEL | Temp sensor before cat | Check (your one EGT?) |
| 10-11 | GRY/WHT, BRN | Temp sensor before DPF | Check (your one EGT?) |
| 12-14 | BRN/ORG, BLK, BLU/GRY | DPF differential pressure sensor | Depin? |
| 15 | BRN/GRN | Oil condition sensor | Keep |
| 18, 20 | BLK/RED, YEL/BLK | SCR metering module | Depin? |
| 19 | GRY/GRN | Compressor bypass valve | Keep |
| 21 | GRY | Wastegate valve | Keep |
| 24 | GRY/RED | Engine mount changeover valve | Check (mount choice) |
| 25, 52, 54 | YEL, BLU/BLK, BRN/ORG | Exhaust pressure sensor before turbine | Keep |
| 26-27 | BRN/WHT, YEL/RED | Temp sensor after LP-EGR cooler | Depin? |
| 29-30 | GRN, BLK/VIO | Coolant temp sensor | Keep |
| 31-32 | YEL, BLK | NOx sensor before SCR (bus) | Depin? |
| 33-35 | BLU/WHT, YEL/BRN, BRN/GRY | Rail pressure sensor | Keep |
| 36-37 | YEL/VIO, BRN/YEL | Camshaft sensor | Keep |
| 47 | WHT | Turbine control valve | Keep |
| 48 | WHT/BRN | Swirl flap actuator signal | Depin? |
| 53 | BLK | LP-EGR position signal | Depin? |

## DDE X200061 (injectors and switchover valve, all Keep)

| Injector | Pins and wires |
|---|---|
| 1 | 2 RED/WHT, 12 BRN/WHT |
| 2 | 7 BRN/BLU, 10 RED/BLU |
| 3 | 6 RED/YEL, 8 BRN/YEL |
| 4 | 9 RED/GRN, 11 BRN/GRN |
| 5 | 1 RED/BLK, 3 BRN/BLK |
| 6 | 4 BRN/VIO, 5 RED/VIO |

Pin 17, GRN/VIO: switchover valve, via X4220 pin 10. The connector page does not list it.

## DDE X200052 (pins 1-12 unused)

| Pin | Wire | Signal as listed | Status |
|---|---|---|---|
| 13 | WHT/BRN | Transfer pump | Depin? |
| 14 | GRN | SCR metering pump | Depin? |
| 15, 16, 18 | BRN/GRY, WHT, BLU/WHT | Tank heater power switch | Depin? |
| 17 | ? | SCR switch-over valve | Depin? |
| 19 | VIO | "Fuel level sensor, passive tank" | Depin? (verify) |
| 20 | GRN/YEL | "Fuel level sensor, active tank" | Depin? (verify) |

Pins 19 and 20 are probably SCR fluid levels, since "active/passive tank" is SCR wording. That is an inference.

## Transmission X8532 (16 pins)

| Pin | Wire | Signal | Status |
|---|---|---|---|
| 2 | YEL | CAN low | Keep |
| 3 | WHT | PA bus to CAS | Source |
| 6 | BLK | CAN high | Keep |
| 8 | BLU | Gear selector switch signal | Source (shifter ESP32) |
| 9 | GRN | Terminal 15 (via X10547) | Source |
| 10 | VIO | Park position signal to CAS | Check |
| 13, 16 | BRN, BRN/VIO | Ground | Keep |
| 14 | RED | Terminal 30 (fuse F13) | Source |

## Transfer case X8603 (8 pins)

| Pin | Wire | Signal | Status |
|---|---|---|---|
| 1 | RED/WHT | Terminal 30 (fuse F92) | Source |
| 2 | BRN | Ground | Keep |
| 3 | GRN/RED | Terminal 15 wake-up | Source |
| 6 | BLU/RED | PT-CAN high | Keep |
| 7 | RED | PT-CAN low | Keep |
| 8 | RED/GRN | Terminal 30G (fuse F125) | Source |

Pins 4 and 5 unused.

## A/C compressor and pressure sensor (read from diagram images)

| Part | Pin | Wire | Goes to |
|---|---|---|---|
| Compressor control valve | 3 | WHT, then BLU/BRN or BLU/GRY | JBE pin 7 |
| Compressor control valve | 1 | WHT/BLK, then BLK/GRY | JBE pin 1 |
| Compressor control valve | 2 | BRN or BRN/ORG | Ground X2042 (diesel) |
| Refrigerant pressure sensor | 9 | BLU/BLK | JBE pin 30 |
| Refrigerant pressure sensor | 3 | BLK/VIO | JBE pin 51 |
| Refrigerant pressure sensor | 7 | BRN/WHT | JBE pin 26 |

Wire colors at the valve differ between diagram variants, so go by pin position on your harness.

## Electric fan (diesel)

| Part | Connection |
|---|---|
| Fan power | 100 A fuse F171 (850 W) or 60 A fuse F45 (400/600 W), through the cut-out relay, to fan pin 2 (RED) |
| Fan ground | Fan pin 1 (BRN), X14054 |
| Fan signal | Fan pin 4 (BLK/GRN) to DDE |
| Relay coil | Pin 1 RED/YEL from fuse F107 (5 A); pin 2 BRN/WHT to DDE |

Diagrams: https://lemon-manuals.la/images25/VA359660/ , VA359661, VA359662 (basic A/C), VA359655 (other variant)

## Starting and charging (read from diagram images)

| From | To | Wire | Note |
|---|---|---|---|
| CAS pin 22 | Starter solenoid X2025, via X6011 pin 2 | BLK, then BLK/YEL | No starter relay shown. Needs a new switch source |
| CAS pin 28 | DDE pin 34, connector printed as "X2412" | BLK/GRN | Engine performance diagram and pinout page both put start signal on X20001 pin 7 (BLK), so "pin 34" here looks wrong |
| CAS pin 41 | TCU pin 10, via X6031 pin 4 | BLU, then VIO | Park signal |
| CAS pin 30 | TCU pin 3, via X6031 pin 12 | WHT | PA bus |
| Alternator pin 1 | DDE X20008 pin 17 | VIO | BSD, keep |
| Jump start point | Starter B+ X6512 and alternator B+ | RED | Heavy power cables |

Diagrams: https://lemon-manuals.la/images25/VA359591/ (starting), https://lemon-manuals.la/images25/VA359589/ (charging)

## Transfer case: what the diagrams add

The diagram calls the 8-pin module plug X10594 (the connector page calls it X8603). Fuses: F92 25 A on pin 1, F125 5 A on pin 8. Ground X498.

**X80003, module to transfer case** (needed for the ATC700 controller)

| Pin | Wire | Goes to |
|---|---|---|
| 1 | YEL | Classification resistor pin 1 |
| 2 | BLK | Actuator plug pin 4 |
| 3 | BRN | Actuator plug pin 8 (motor) |
| 4 | RED/WHT | Actuator plug pin 1 (motor) |
| 5 | BRN | Classification resistor pin 2 |
| 6 | VIO | Actuator plug pin 3 |
| 7 | RED/WHT | Actuator plug pin 6 |
| 8 | BLU | Actuator plug pin 2 |

## BMW gear selector switch (for the shifter ESP32)

| Pin | Wire | Function |
|---|---|---|
| 1 | RED/YEL | Power, fuse F15 10 A |
| 2 | WHT | Direct wire to TCU pin 8 (BLU at the TCU) |
| 3 | RED | PT-CAN |
| 4 | BLU/RED | PT-CAN |
| 5 | GRN/RED | Wake-up |
| 6 | BRN | Ground X494 |

TCU supply is fuse F13 15 A. The diagram shows TCU pin 9 (GRN) going to the data lines, and the connector page calls it terminal 15.

Diagrams: https://lemon-manuals.la/images25/VA362584/ (transmission), https://lemon-manuals.la/images25/VA362587/ (transfer case)

## Source pages

Base: https://lemon-manuals.la/BMW/2011/X5%2035d/Repair%20and%20Diagnosis/Quick%20Lookups/Wiring%20Diagrams/Connector%20End%20Views%20%28E70%29/

The connector index was only partly read. X20002 (power) came from the wiring diagrams.

## Fault codes to plan around

From the manual's M57 DTC list. Triage is our reading, untested.

| Area | Codes | Plan |
|---|---|---|
| Vehicle speed from DSC | P0500 / 49F3 | Gateway supplies it |
| Instrument cluster / outside temperature | U0155, P110F | Gateway supplies or mask |
| Transmission | U0101 | Keep on PT-CAN |
| Glow module, LIN (U0106), main relay, throttle, turbo controls, O2 and exhaust temperature | | Keep the hardware |
| SCR, NOx, swirl flaps, EGR, DPF | | Depin candidates once the tune is verified by reading codes |

X8603 colours here differ from those in [e70-35d-wiring.md](e70-35d-wiring.md) on pins 1, 3, 6, 7 and 8. Meter the donor harness.
