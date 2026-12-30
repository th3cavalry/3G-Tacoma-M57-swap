# Tacoma side wiring for the M57 swap

2016 Tacoma TRD Sport, 4WD, automatic, smart key. **Status: `listed`.** Read from LEMON manual diagrams on 2026-12-30, written in our own words. Not checked on any physical part. Diagrams are not stored here. Confirm on the truck before cutting. Items marked *(inference)* are not shown on the diagrams.

## Starting (smart key)

Path: certification ECU STAR (C27 pin 10, VIO) > park/neutral switch pin 4 (LT BLU) > switch pin 5 (PNK) > ST relay coil pin 1 (YEL) > coil pin 2 to ground.

| Item | Detail |
|---|---|
| ST relay pin 5 | Feed from AM2 1 fuse, 30 A |
| ST relay pin 3 | RED, to starter solenoid |
| ECM STA pin 12 (YEL), NSW pin 13 (VIO) | Sense only. The ECM does not command the relay |

To do: check BMW solenoid current against the 30 A fuse. The park/neutral switch is on the Toyota transmission, so it must still follow the shifter. Test whether the certification ECU cranks with the ECM missing.

## Charging

ALT fuse 140 A (3.5L). Toyota alternator is on LIN to the ECM. Check BMW alternator rating before reusing the fuse and cable.

## CAN

| Point | CAN high | CAN low |
|---|---|---|
| DLC3 | pin 6, BLU | pin 14, WHT |
| ECM (3.5L) | pin 27, BLK | pin 35, WHT |
| Junction connector J16, ECM side | pin 5, BLK | pin 15, WHT |

On this bus: meter, steering sensor, main body ECU, certification ECU, 4WD ECU, airbag sensor, A/C amplifier, TPMS, skid control, ECM, network gateway ECU, DLC3.

Terminator check: measure DLC3 pins 6 to 14 with power off, ECM plugged in and unplugged.

## Accelerator pedal sensor

| Pin | Wire | Function | ECM pin (3.5L) |
|---|---|---|---|
| 4 | RED | Supply 1 (VCPA) | 19 |
| 6 | PNK | Signal 1 (VPA) | 26 |
| 5 | LT GRN | Ground 1 (EPA) | 27 |
| 1 | WHT | Supply 2 (VCP2) | 29 |
| 3 | GRY | Signal 2 (VPA2) | 21 |
| 2 | VIO | Ground 2 (EPA2) | 28 |

DDE side: X20001 pins 38, 39 (supply), 28, 29 (signal), 18, 23 (ground). Pair them only after matching against the BMW pedal. Voltage curves likely differ *(inference)*. Mounting the BMW pedal avoids a converter.

## Cruise stalk

Resistor ladder through the spiral cable: pin 1 CCS (BLK), pin 2 ECC (WHT/BLK). Switches: on/off, +RES, -SET, cancel. Measure each resistance.

## Brake switch

Stop lamp switch: pin 2 RED (STOP fuse 10 A), pin 1 BLU or LT BLU out. One contact only. The DDE expects a brake signal (X20001 pin 3) and a test signal (pin 11).

## Manual A/C

The A/C amplifier, not the ECM, drives the compressor clutch.

| Item | Detail |
|---|---|
| Amplifier pin 18 (MGC, GRN) | Controls MG CLT relay coil |
| MG CLT relay feed | LT GRN, IG1 2 fuse 10 A |
| MG CLT relay output | VIO, to compressor clutch pin 1 |
| Lock sensor | Compressor pins 2 (GRN) and 3 (WHT), to amplifier pin 4 |
| Pressure sensor | Pin 3 RED (supply), pin 2 VIO (signal), pin 1 GRY (ground); colors at the sensor |
| Amplifier pin 9 (ACT, RED) | ECM pin 16 |
| Amplifier pin 37 (AC1, ORG) | ECM pin 1 |
| Amplifier CAN | pin 10 high (BLU), pin 11 low (WHT) |

Ideas *(inference)*:
- Use the relay output for the BMW compressor clutch if it has one.
- The BMW control valve still needs its own driver.
- Without a lock sensor signal the amplifier may drop the clutch, so plan to supply one.
- Keep the Toyota pressure sensor in the custom lines.
- Something must stand in for the ECM on ACT and AC1.

## Diagrams

- Starting/charging: https://lemon-manuals.la/images25/VA490110/ and VA490108
- Data lines, cruise, A/C: System Wiring Diagrams pages under https://lemon-manuals.la/Toyota/2016/Tacoma%20TRD%20Sport%2C%204D%20Pickup%20Crew%20Cab%2C%204WD%2C%20Automatic%20Trans/Repair%20and%20Diagnosis%20%28Single%20Page%29/Quick%20Lookups/Wiring%20Diagrams/System%20Wiring%20Diagrams/

## Still to pull

4WD / transfer case, transmission and shift interlock, 3.5L engine performance (fuel pump and other feeds lost with the ECM), power and ground distribution.
