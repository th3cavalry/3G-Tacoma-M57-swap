# Parts and systems manifest

Master list of components and decisions, merged from a memory export of earlier planning in another AI assistant (Gemini, pasted Dec 12, 2026) and updated with the owner's answers the same day. Apart from the conflicts table below, it has **not** been checked against the rest of this repo's notes. Everything is `untested`.

The export mentions future phases and deferred chassis upgrades, but the pasted text ends at the ECU section, so those are missing. Paste them in if they exist.

## 1. Vehicles and drivetrain

| Item | Detail |
|---|---|
| Target chassis | 2016 Toyota Tacoma Double Cab TRD Sport 4x4 |
| Donor engine | US-spec BMW E70 X5 xDrive35d 3.0L twin-turbo diesel. It is the only M57 version used in the USA (notes call it both M57TU2 and M57D30T2) |
| Inventory | 2 complete E70 M57 drivetrains |
| Transmission | ZF 6HP28 automatic, keeping the stock Bosch GS19D mechatronics unit |
| Transfer case | BMW ATC700 |

## 2. Mechanical, oiling, fuel and exhaust

Mounts and oiling are still in planning. The truck is off-road only but should still be comfortable.

| System | Plan |
|---|---|
| Engine mounts | Custom-fabricated, drafted on paper first. Weighing vacuum mounts against polyurethane bushings (NVH versus durability); comfort counts even though the truck is off-road only |
| Oil pan | Custom baffled steel wet sump (chosen over dry sump), built to clear the Tacoma steering rack and front differential |
| Oil filter | Remote filter relocation plate |
| Fuel pumps | Two external Bosch 044 pumps, on hand |
| Fueling approach | **Undecided.** One option is to keep the BMW fuel pump module (EKP) and have it control the 044 pump |
| Fuel lines | -8 AN suction with 100-micron pre-filters; -6 AN return with a bypass fuel pressure regulator |
| Range estimate | About 25-27 MPG gives roughly 527-570 miles on the stock 21.1 gal tank, or roughly 792-891 miles with a 33 gal tank. These are planning estimates, not measured |
| Exhaust | Custom downpipe to clear firewall, frame rail and front driveshaft. Emissions hardware already deleted |

## 3. Electrical architecture

- **Modules kept on the BMW PT-CAN bus:** DDE7 (EDC17CP09), CAS3 with donor keys and wiring pigtail, and the 6HP28 GS19D controller. Bus is terminated to about 60 ohm. Body modules (KBE and similar) are skipped.
- **Starting:** keep the Tacoma's factory push-button start. Tacoma IG2 drives the BMW terminal 15 wake-up; the Tacoma start signal drives starter cranking.
- **Authentication:** the donor CAS3 and its keys are kept so the DDE7 and GS19D see the genuine donor security set. (Everything is from one married donor.)

### Accelerator pedal signal conditioning

- **Problem:** the E70 pedal uses two tracks in a 2:1 voltage ratio with a mechanical kickdown detent. The Tacoma pedal gives a parallel, offset output, which causes DDE7 plausibility faults.
- **Hardware option:** custom 50 x 40 mm 2-layer KiCad board with isolated ground domains, dual-channel op-amps (TLV9062QDRQ1), 0.1% resistors and TVS protection, scaling the Tacoma pedal for the DDE.
- **Preferred option (per the export):** change the DDE firmware to accept Toyota pedal signals. This will probably be the route chosen.

## 4. Firmware and cab controls

- **Platform:** Autosport Labs ESP32-CAN-X2 for Toyota/BMW CAN translation.
- **Shifter:** a dedicated ESP32 reads the Toyota console shifter position (believed to be hall sensors, unconfirmed), translates it (PRND, Sport, +/- bump shifts, with brake interlock and software debouncing) into what the BMW bus needs, and sends the BMW gear-selector frames (0x192 and 0x198 per the export; unconfirmed on the E70) to the 6HP28 controller. The GS19D stays in place.
- **Dual-CAN bridge:** moves RPM, coolant temperature, speed and gear state from the BMW bus to the Tacoma cluster and chassis network.
- **ATC700 controller:** reads the factory Tacoma 4x4 selector, runs custom C++ wheel-slip detection and PID control of the clutch-pack actuator to manage torque split and lockup.

## 5. ECU calibration and tooling

- **ECU:** Bosch EDC17CP09, SW 1037550612 (2 MB binary), currently flashed with a DPF/EGR-deleted Tunezilla Stage 2.9 map.
- **XDF library:** [EDC17CP09-Master-XDF-Library](https://github.com/th3cavalry/EDC17CP09-Master-XDF-Library) maps the SW 1037550612 binary against A2L offsets (0x8002xxxx / 0x8003xxxx) for standalone use:
  - Mask the CAN-timeout faults for missing modules (Com_ and DSM_ groups) so the DDE doesn't enter limp mode without the DSC, KOMBI, JBE or EKP.
  - Disable fallback torque limits, vehicle-speed limits (VehV_), brake-switch plausibility overrides (Brk_), and fan and alternator bus faults (Fan_, Alt_).

## Conflicts between the export and earlier notes

| Topic | Resolution |
|---|---|
| Intended use | **Resolved.** Off-road only, but comfort still matters. The 80% street assumption in the export is dropped; NVH stays a factor in mount choice |
| Shifter | **Resolved.** Separate ESP32 that reads the Toyota shifter, translates the position and sends BMW frames; the gateway is not involved. Still to confirm: the Toyota shifter's sensor type and pinout, and frame 0x198 on an E70 (not yet in [can-reference](can-reference.md)) |
| Engine code | **Resolved.** It is the US-market M57, the only version used in the USA. The two names in the notes refer to it |
| Fuel pump module | **Open.** May keep the BMW module (EKP) to control the Bosch 044 pump. Until decided, fault 49B8 stays an open item |
| Pedal | **Open.** Needs a decision, and a finished design if the board route is chosen |
| Starting | **Open.** Needs a wiring plan and a check of how the CAS expects to be woken |
| Drivetrain count | **Open.** Note which is for install and which is spare/bench |

## Left out on purpose

The export also mentions earlier-evaluated fallback approaches for the security system. Those are not recorded here. This project keeps the genuine donor CAS and keys.
