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

Stop lamp switch, two contacts (engine performance diagram):

| Pins | Wires | Use |
|---|---|---|
| 2 to 1 | RED (STOP fuse 10 A) to BLU / LT BLU | Stop lamps, skid ECU, shift lock |
| 4 and 3 | BLK, VIO | Second contact to the ECM (ST1-) |

The DDE expects a brake signal (X20001 pin 3) and a test signal (pin 11). The ECM goes away, so the second contact is free to rewire.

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

## Ground point ED leaves with the 2GR

On the 3.5L these ground through junction connectors J13/J14 and J15 to point ED, on the rear of the left cylinder bank:

- Transfer shift actuator (pins 6, 10) and front ADD actuator (pin 4)
- DLC3 pin 5
- Floor shift switch (pin 2), spiral cable (pin 2)
- Canister pump module (pin 4), skid ECU pin 27 (vacuum booster)

Move this ground to a new point before removing the engine. ECM and coil grounds (EE, EF) go with their parts.

## Engine power and fuel pump

- The ECM switches EFI main relay 1 (MREL). Relay 1 output feeds the coil of relay 2. With no ECM, neither should close (reading of the diagram).
- Fuel pump control ECU (left side, under the truck): pin 1 +B PNK from EFI main relay 2, pin 2 FPC VIO from the ECM, pin 3 ground. The stock tank pump will not run without a new supply and drive.
- Give the DDE main relay its own fused feed from the battery (E70 uses 80 A).

## Power distribution

| Item | Detail |
|---|---|
| IG2 main relay | Engine room R/B, coil driven by the certification ECU |
| ACC, IG1 relays | Driver side junction box, driven by the certification ECU |
| AM2 1 | 30 A, starter relay feed |
| AM2 2 | 7.5 A, certification ECU supply |
| STOP | 10 A |
| EFI MAIN | 30 A |

## Park/neutral switch (on the transmission)

| Pins | Function |
|---|---|
| 4, 5 (LT BLU, PNK) | Start circuit |
| 2, 1 (YEL, RED) | Feed and reverse: reverse lamps and ECM R |
| 6 (WHT) | P |
| 9 (ORG) | N |
| 7 (BLK) | D |

## Shifter and interlock

- Shift lock ECU: pin 4 STP (BLU), pin 5 IG (LT GRN), pin 3 P2 (VIO) to certification ECU pin 22. The certification ECU gets Park from the shifter, so keep this wire.
- Floor shift switch: 1 SFTD (RED), 3 SFTU (GRN), 4 IG (YEL), 5 S (PNK), 2 ground. These went to the ECM.
- Steering lock actuator talks to the certification ECU (pins 23, 24, 6); fed by IG2 7.5 A and STRG LOCK 20 A.

## Certification ECU to ECM

Besides CAN, two hard wires: certification ECU pin 6 (EFIO) to ECM IMI, pin 7 (EFII) from ECM IMO. Test whether the truck still cranks with the ECM unplugged.

## 4WD

4WD ECU: +B WHT pin 21 (ECU-B 2 10 A), IG YEL pin 4 (4WD 10 A), CAN pins 20 (ORG) and 40 (WHT), all on connectors F12 / F13.

| Part | Wiring to the 4WD ECU |
|---|---|
| Control switch | pin 2 (2-4, GRY), pin 3 (LO, VIO) |
| Transfer shift actuator | 1 TM2 BLU, 2 TM1 GRN, 3 TL1 YEL, 4 TL2 LT BLU, 5 TL3 BLK, 12 ORG |
| Front ADD actuator | 1 DM1 RED, 2 DM2 LT BLU, 3 ADD BLU, 5 DL2 PNK, 6 DL1 LT GRN |

Transfer actuator pin 9 (L4, VIO) and the 4WD ECU 4WDL line also reach the skid ECU. The control switch is the input for the ATC700 controller's 2WD/4H/4L selection.

## Instrument cluster

- Speed: skid ECU SP1 feeds the meter, and the meter drives the speed line to the ECM, certification ECU and others. It does not depend on the ECM.
- Engine oil pressure switch (meter pin 25) and oil level switch (pin 36) wire straight from the 2GR. Both need a stand-in.
- Fuel gauge sender stays on the Toyota tank (meter pins 21, 23).

## Brakes

This truck has the **vacuum booster** (owner, 2026-12-30).

- Feed the booster from the M57's vacuum pump.
- Keep the vacuum warning switch wired: it shares the meter's brake warning input (pin 28, LT GRN) with the fluid level switch.
- Skid ECU: pin 12 IG1 (GRN), pin 14 SP1 (GRN) to the meter, pin 35 STP (LT BLU). ADD/4WD signals arrive on pins 3 and 5.

## Diagram pages

LEMON System Wiring Diagrams: Anti-Theft, Engine Performance 3.5L, Power Distribution, Ground Distribution, Shift Interlock, Transmission 3.5L, Instrument Cluster, Anti-lock Brakes.
