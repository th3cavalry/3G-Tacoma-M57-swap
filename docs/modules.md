# Donor modules

What happens to each module from the donor X5. Status for every row is `untested`.

**2026-12-16: no CAS3.** The CAS3, JBE and keys are not used; the DDE and EGS have their immobiliser function removed ([subsystems/14](subsystems/14-immobiliser-and-security.md)). Power-up and start are in [subsystems/06](subsystems/06-power-and-start.md).

Needed-by and fault-code links come from community fault lists and CAN databases (see [research-sources](research-sources.md)). IDs come from E8x/E9x databases; the E70 shares the core set but must be checked on the bench.

| Module | Plan | Needed by | Frame (ID) | DDE fault | Notes |
|---|---|---|---|---|---|
| DDE (EDC17CP09) | **Keep**, run standalone, immobiliser removed | - | - | - | Fault table has 1,240 codes, each with a class byte. SW 1037550612, HW 0281017487 |
| EGS (6HP28 controller, GS19D) | **Keep**, immobiliser removed | - | 0x0B5, 0x0BA, 0x1A2, 0x1D2 (PT-CAN) | - | Logic not modified. Gateway must supply what it expects |
| CAS3 | **Remove** | (was EGS / DDE pairing, KL15, 15WUP, KL50, 0x130) | 0x130, 0x2FC | CAS/EWS-interface faults, to be found on the bench | Replaced by KL15/15WUP relay, STAR + P/N starter path, gateway 0x130 if needed |
| DSC (ABS / traction) | **Replace**: gateway builds frames from Toyota ABS/VSC | DDE, EGS, ATC700, EMF | wheel speeds 0x0CE, speed 0x1A0, torque cut 0x0B6 | 3F62 (vehicle speed via CAN) | Traction-control torque cut cannot be handled by disabling. Toyota frame for it is unknown, needs a log with TC active |
| KOMBI (cluster) | **Disable** (Tacoma cluster stays) | DDE | 0x1B4 | 4992 | |
| JBE (junction box, K-CAN/PT-CAN gateway) | **Disable** (no CAS3, so not needed) | DDE | relays 0x194, 0x1B5 | via 4C03, 4BF3 | In the E70 it also drives the A/C control valve; XIAO #3 does that here |
| IHKA (climate) | **Disable** (Tacoma climate stays) | DDE | 0x1B5 (A/C load torque) | 4BF3 | Gateway may send 0x1B5 from the Tacoma A/C request instead of masking 4BF3 |
| SZL (steering column switches) | **Disable** | DDE | 0x194 (cruise stalk), 0x1D6 (wheel buttons) | 4C03 | Cruise on the DDE would need a Toyota stalk translated to 0x194 plus brake/clutch cancel inputs |
| EKP (fuel pump module) | **Undecided**, may keep | DDE | 0x335 | 49B8 | Overseas practice: ignition-relay pump + 49B8 mask. If kept, it needs 15WUP and may carry a terminator |
| ACSM (crash) | Disable | DDE? | - | none matched | Safety note: this removes crash detection from the engine side |
| EMF (park brake) | Not used | EGS? | - | none matched | Carried one of the two PT-CAN terminators in the E70 |
| ComBox | Disable | none found | - | none | |
| IBS (battery sensor) + generator | **Keep** | DDE | BSD (not CAN) | none matched | |
| GWS (gear selector) | **Replace**: shifter ESP32 (Toyota shifter in); real E70 GWS as fallback | EGS | 0x198 (E6x analogy), 0x192 (E65) | n/a | |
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

CAS-related faults (start enable, EWS interface, 0x130 timeout) will be added once they appear on the bench without the CAS3.
