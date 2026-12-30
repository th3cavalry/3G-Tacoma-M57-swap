# Wiring draft: BMW electronics in the Tacoma

**Rough draft, `untested`.** One page showing how it could all connect. It will change. Do not cut or power anything from this page alone.

Marks: **(D)** read from a LEMON manual diagram, **(P)** our plan, **(?)** open.

Detail: [e70-35d-dde-keep-depin](e70-35d-dde-keep-depin.md), [tacoma-wiring](tacoma-wiring.md), [subsystems](subsystems/README.md).

## 1. Big picture

```mermaid
flowchart LR
  BAT[Battery] --> BFB[BMW fuse and relay box]
  BAT --> TJB[Toyota fuse boxes, stock]
  SK[Smart key / certification ECU] --> KL15[KL15 relay]
  SK --> START[Start path]
  KL15 --> DDE
  KL15 --> EGS[6HP28 EGS]
  BFB --> DDE
  BFB --> EGS
  DDE --- PT((BMW PT-CAN))
  EGS --- PT
  X1[XIAO 1: shifter] --- PT
  X2[XIAO 2: transfer case] --- PT
  GW[CAN-X2 gateway] --- PT
  GW --- TC((Toyota CAN))
  TC --- METER[Cluster, ABS, body, 4WD ECU, A/C amp]
  X3[XIAO 3: Toyota I/O] --- TC
```

## 2. Boxes to add

| Box | Contents | Where (P) |
|---|---|---|
| BMW fuse and relay box | Main feeds, DDE main relay, engine fuses, KL15, starter, fan, pump relays | Engine bay |
| Controller box | Gateway, XIAO 1, 2, 3 | Cab |
| DDE | Donor module, Toyota ECM wires repinned into its connectors (section 14) | Where the Toyota ECM was, right end of dash |
| EGS | Donor module | BMW mounting or cool airflow |

## 3. Power

| Circuit | Fuse | Feeds | Note |
|---|---|---|---|
| DDE main feed | 80 A | DDE main relay | E70 F176 (D). Own fuse at the battery (P) |
| Engine fuse 1 | 20 A | Engine loads | Trace on donor (?) |
| Engine fuse 2 | 20 A | Engine loads | Trace on donor (?) |
| Engine fuse 3 | 30 A | DDE X20002 pins 4, 6, 8 | Labelled "hot at all times" (D). Meter it (?) |
| Engine fuse 4 | 10 A | Engine loads | Trace on donor (?) |
| EGS battery | 15 A | X8532 pin 14 | E70 F13 (D) |
| Transfer motor | 25 A | XIAO 2 motor driver | BMW's module fuse (D) |
| Cooling fan | 60 or 100 A | Fan pin 2 | By fan wattage (D) |
| Fan relay coil, fan side | 5 A | Fan relay pin 1 | (D) |
| Alternator | Sized to the BMW unit | B+ to battery | Stock Toyota ALT fuse is 140 A (?) |
| Glow module | (?) | Glow module power | Copy the donor |
| Fuel pump(s) | (?) | Bosch 044 via relay | Size from pump draw |
| Controllers | Small, each | XIAO buck converters, gateway | (P) |

Reusing the donor's engine fuse carrier and relay is the easiest path (P).

## 4. Grounds

| Ground | What lands there |
|---|---|
| Engine strap to frame and body | Heavy cable, do this first |
| DDE | X20002 pins 3, 5, 7 (BRN) |
| EGS | X8532 pins 13, 16 |
| Old point ED | Move to a new point: transfer actuator, ADD actuator, DLC3 pin 5, shift switch, spiral cable, canister pump (D) |
| Fan | Fan pin 1 |
| Controllers | One star point (P) |

## 5. Ignition and start

```
Certification ECU --> Toyota IG2 or IG1 --> kill switch --> KL15 relay coil
KL15 relay output --> DDE X20001/25 (terminal 15) and /13 (wake)
                  --> EGS X8532/9 (wake)
                  --> CAN wake line, XIAO 1

Certification ECU STAR (C27-10, VIO) --> kill switch --> P/N interlock --> BMW starter relay --> solenoid
```

- P/N interlock, option A: relay driven by EGS park/neutral, X8532 pin 10 (current baseline, P).
- P/N interlock, option B: keep the Toyota range switch start contacts, pins 4 to 5 (LT BLU, PNK), now confirmed (D). Fewer parts.
- DDE start signal: X20001 pin 7 (BLK), 12 V while cranking (?).
- DDE main relay: the DDE grounds the coil through X20002 pin 2.
- The certification ECU compares CAN engine speed with a wired NE pulse (C27-14). XIAO 3 or the gateway makes that pulse (P).
- Keep the EFIO / EFII lines (cert ECU 6 and 7) in mind if it will not crank with the ECM gone (?).

## 6. CAN

| Bus | Devices | Tap |
|---|---|---|
| BMW PT-CAN | DDE (X20001: 20 high BLU/RED, 19 low RED), EGS (X8532: 6 high BLK, 2 low YEL), XIAO 1, XIAO 2, gateway | New twisted trunk, 120 ohm at both ends |
| Toyota CAN | Stock modules, gateway, XIAO 3 | Old ECM connector: 27 high BLK, 35 low WHT |

The CAN wake line runs beside the BMW pair as a third wire.

## 7. DDE connectors

| Connector | Goes to |
|---|---|
| X20008, X20009 | Donor engine harness, sensors and actuators, as is |
| X200061 | Injectors, as is |
| X200052 | SCR system. Depin candidates once the tune is verified |
| X20002 | Power and ground (sections 3, 4) |
| X20001 | Chassis side, below |

| X20001 pin | Signal | Connects to |
|---|---|---|
| 3, 11 | Brake, brake test | Section 9 |
| 7, 13, 25 | Start, wake, terminal 15 | Section 5 |
| 10, 33 | Fan signal, fan relay | Fan and relay |
| 19, 20 | PT-CAN | BMW trunk |
| 38, 39 | Pedal supplies (YEL, YEL/GRN) | BMW pedal |
| 28, 29 | Pedal signals (WHT, WHT/GRN) | BMW pedal |
| 18, 23 | Pedal grounds (BRN/GRN, BRN) | BMW pedal |
| 27 | Crankcase breather heater | On engine |
| 35 | Battery sensor | BMW sensor on battery, or drop (?) |
| 40 | E-box fan | Optional |
| 1, 9, 32 | NOx and SCR | Depin candidates |
| 2, 16, 17, 24, 36 | Shutter, TD, fuel heater, aux heater, bus signal | Not planned (?) |

Alternator data: X20008 pin 17 (VIO). Glow module: X20008 pins 14, 15.

## 8. Transmission and shifter

**EGS X8532**

| Pin | Connects to |
|---|---|
| 2, 6 | PT-CAN |
| 9 | KL15 / wake |
| 10 | P/N interlock (option A) |
| 14 | 15 A battery feed |
| 13, 16 | Ground |
| 3 | PA bus to CAS. Not connected (?) |
| 8 | Selector LIN. Leave off at first; add LIN to XIAO 1 if needed (?) |

**Shifter:** Toyota lever stays. Toyota range switch is remote-mounted on the cable. XIAO 1 reads both and talks to the EGS on PT-CAN.

| From | Pins | To |
|---|---|---|
| Range switch | 2 feed (YEL); 6 P, 1 R, 9 N, 7 D (D) | XIAO 1 through optos |
| Range switch | 2 to 1 | Reverse lamps stay on the Toyota circuit |
| Floor switch | 1 "-", 3 "+", 5 S, 4 IG, 2 ground | XIAO 1 |
| Shift lock | Keep Toyota shift lock ECU, or XIAO 1 drives the solenoid (?) | Keep P2 to cert ECU pin 22 |

## 9. Pedals, brake and cruise

- **Accelerator:** mount the BMW pedal. No converter.
- **Brake:** the Toyota switch has two contacts. Lamp contact (1-2) stays stock. BMW needs a signal that is grounded at rest (pin 3) and a test signal that is 12 V when pressed (pin 11). Use an inverter off the second contact, or fit a BMW switch beside the Toyota one (?).
- **Vacuum booster:** feed from the M57 vacuum pump.
- **Cruise:** Toyota stalk (CCS BLK, ECC WHT/BLK) into XIAO 3 or the gateway, sent to the DDE as CAN 0x194 (?).

## 10. Transfer case and 4WD

The Toyota 4WD ECU stays and runs the front ADD actuator. XIAO 2 pretends to be the Toyota transfer actuator and drives the ATC700.

| Toyota side (old actuator plug) | XIAO 2 |
|---|---|
| TM1, TM2 motor commands | Inputs |
| TL1, TL2, TL3, 4WD position outputs, L4 | Outputs |
| Dial lines LO, 2-4 | Optional tap |

| ATC700 X80003 (35d diagram) | Connects to |
|---|---|
| 3 (BRN), 4 (RED/WHT) | Motor, to motor driver |
| 2, 6, 7, 8 | Position sensor. Functions unknown, measure first (?) |
| 1, 5 | Classification resistor. Record its value |

The BMW transfer case module (X8603) is not used.

## 11. A/C, cooling, fuel

```
Toyota knobs --> A/C amp --MGC--> MG CLT relay --> DDE permit relay --> BMW compressor clutch
XIAO 3 --PWM--> compressor control valve (pin 2 to ground)
XIAO 3 --fake lock pulse--> A/C amp
```

- Keep the Toyota pressure sensor in the new lines.
- ACT and AC1 (amp 9 and 37) need a stand-in for the ECM (?).
- **Fan:** BMW fan and cut-out relay. Relay coil pin 2 to DDE pin 33, fan pin 4 to DDE pin 10.
- **Fuel:** stock pump control loses the ECM. Simplest start is a KL15 relay driving the pump(s), with an inertia or rollover cut-off (P). Keeping the BMW pump module is still an option (?).

## 12. Toyota leftovers

| Item | Plan |
|---|---|
| Tach, coolant, MIL, gear, charge lamp | Gateway sends on Toyota CAN |
| Speedometer | Stock, from skid ECU |
| Fuel gauge | Stock tank sender |
| Oil pressure and level (meter pins 25, 36) | XIAO 3 stands in (?) |
| Steering lock, smart key, lights, body | Stock |

## 13. Settle these first

1. Start option A or B.
2. Does the certification ECU crank with no ECM?
3. Fuel pump control.
4. Brake: inverter or second switch.
5. Fuse 3 and the other engine fuses, traced on the donor.
6. ATC700 sensor pins.

## 14. Repinning the Toyota ECM wires (owner plan, 2026-12-30)

The DDE sits where the Toyota ECM was. Toyota terminals will not fit the DDE connectors, so each reused wire needs a new BMW terminal or a pigtail splice. Check every wire by continuity; colours are from the diagrams.

| Toyota ECM wire | To | Note |
|---|---|---|
| STA, E13-12 (YEL) | DDE X20001/7 | Confirm the DDE accepts this level (?) |
| STP, E13-16 (PNK) | DDE X20001/11 (test) | 12 V when pressed |
| ST1-, E13-15 (VIO) | Inverter, then DDE X20001/3 | Wrong polarity for direct connection (?) |
| IGSW, E14-7 (PNK) | KL15 relay coil, via kill switch | Meter when it is live (?) |
| Pedal VCPA 19, VCP2 29 | DDE X20001/38, 39 | BMW pedal at the far end; match tracks first |
| Pedal VPA 26, VPA2 21 | DDE X20001/28, 29 | Same |
| Pedal EPA 27, EPA2 28 | DDE X20001/18, 23 | Same |
| CAN E13-27 (BLK), E13-35 (WHT) | Gateway, **not** the DDE | DDE is on BMW PT-CAN |
| CCS, E13-17 (BLK) | XIAO 3 or gateway | Cruise stalk |
| Range P E12-18, R E12-17, N E12-28, D E12-27 | XIAO 1 | Shifter |
| SFTD E13-7, SFTU E13-8, S E13-32 | XIAO 1 | Floor switch |
| NEO wire to cert ECU C27-14 | XIAO 3 | Engine speed pulse |
| ACT, AC1 | XIAO 3 | A/C |
| +B, +B2, BATT | Do not reuse for the DDE | +B is dead without the ECM. Run new fused feeds |
| ECM grounds | Do not reuse | Points ED and EE leave with the 2GR. Run new DDE grounds |

Check that the donor engine harness (X20008, X20009, X200061) reaches the new DDE location through the firewall. It may need extending.

## 15. Firewall pass-through (organised by system)

| Connector | Carries | Suggested type |
|---|---|---|
| Power | DDE supply, grounds, wake-ups, relay controls | DT, or DTP for anything over 13 A per pin |
| Injectors | X200061, 12 wires, each pair twisted | DT 12-way |
| Actuators | Rail valves, throttle, turbo, EGR, glow module LIN and ground | DT |
| Sensors and CAN | All sensor wires, PT-CAN twisted | One large Deutsch DRC |

- Glow plug power runs from the glow module to the plugs on the engine side, so it does not cross the firewall.
- Use different sizes or keys so no two connectors can be swapped.
- Leave about 20% spare cavities and plug unused ones.
