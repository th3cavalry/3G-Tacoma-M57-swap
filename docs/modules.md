# Donor modules

What happens to each module from the donor X5. Status for every row is `untested`.

Needed-by and fault-code links come from community fault lists and CAN databases (see [research-sources](research-sources.md)). IDs come from E8x/E9x databases; the E70 shares the core set but must be checked on the bench.

| Module | Plan | Needed by | Frame (ID) | DDE fault | Notes |
|---|---|---|---|---|---|
| DDE (EDC17CP09) | **Keep**, run standalone | - | - | - | Fault table has 1,240 codes, each with a class byte. SW 1037550612, HW 0281017487 |
| EGS (6HP28 controller, GS19D) | **Keep** | - | 0x0B5, 0x0BA, 0x1A2, 0x1D2 (PT-CAN) | - | Cannot be modified. Gateway must supply what it expects |
| CAS | **Keep** | EGS / 6HP28 | - | - | Needed so the 6HP28 will shift out of park |
| DSC (ABS / traction) | **Replace**: gateway builds frames from Toyota ABS/VSC | DDE, EGS, ATC700, EMF | wheel speeds 0x0CE, speed 0x1A0, torque cut 0x0B6 | 3F62 (vehicle speed via CAN) | Traction-control torque cut cannot be handled by disabling. Toyota frame for it is unknown, needs a log with TC active |
| KOMBI (cluster) | **Disable** (Tacoma cluster stays) | DDE | 0x1B4 | 4992 | |
| JBE (junction box, K-CAN/PT-CAN gateway) | **Disable** | DDE | relays 0x194, 0x1B5 | via 4C03, 4BF3 | Check whether it supplies the DDE with anything else (brake lamp, alternator load) |
| IHKA (climate) | **Disable** (Tacoma climate stays) | DDE | 0x1B5 (A/C load torque) | 4BF3 | Decide if the DDE should drive the A/C compressor clutch |
| SZL (steering column switches) | **Disable** | DDE | 0x194 (cruise stalk), 0x1D6 (wheel buttons) | 4C03 | Cruise on the DDE would need a Toyota stalk translated to 0x194 plus brake/clutch cancel inputs |
| EKP (fuel pump module) | **Undecided**, may keep | DDE | 0x335 | 49B8 | May keep the BMW module and have it control the external Bosch 044 pump. If kept, 49B8 is satisfied by the real module. If dropped, the fault has to be dealt with |
| ACSM (crash) | Disable | DDE? | - | none matched | Safety note: this removes crash detection from the engine side |
| EMF (park brake) | Unknown | EGS? | - | none matched | Carries a PT-CAN terminator |
| ComBox | Disable | none found | - | none | |
| IBS (battery sensor) + generator | **Keep** | DDE | BSD (not CAN) | none matched | |
| GWS (gear selector) | **Replace**: shifter ESP32 (Toyota shifter in) | EGS | 0x192, 0x198 (unconfirmed on E70) | n/a | |
| VTG / ATC700 control | **Replace**: transfer-case ESP32 | none | - | n/a | |

## DDE fault codes matched so far

Six CAN-related codes were matched to a message and confirmed present in this DDE's table:

| Code | Meaning | Message |
|---|---|---|
| CD87 | PT-CAN communication fault | - |
| 3F62 | Vehicle speed via CAN | DSC |
| 4992 | Cluster status | 0x1B4 |
| 4C03 | Cruise stalk | 0x194 |
| 4BF3 | A/C heat flow | 0x1B5 |
| 49B8 | Fuel pump status | 0x335 |

All six currently have class 3, the same as 622 other codes. **What the class values mean is not known yet**, including which one means "do not store, no reaction". Do not change class bytes blind: a code can be a pure log entry or can trigger limp mode.
