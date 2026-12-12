# To do

Ordered roughly by when it blocks something.

## Decisions that unblock other work

- [ ] Intended use: off-road only race truck, or mostly street with some sand? Affects mounts, NVH, cooling and fuel range.
- [ ] Accelerator pedal: change the DDE firmware to accept the Toyota pedal (preferred in the notes), or finish and build the signal-conditioner board.
- [ ] Shifter: separate ESP32 or handled by the gateway. Check frames 0x192 and 0x198 on an E70.
- [ ] EKP fuel pump: keep the BMW pump module or handle fault 49B8 another way. (The notes also list two external Bosch 044 pumps on hand, which suggests the BMW module is not used. Confirm.)
- [ ] Which of the two drivetrains is for install and which is for the bench.

## Before the 2GR comes out

- [ ] Log the stock Tacoma CAN bus: key on, idle, warm-up, driving. Include a run with traction control active so the torque-cut request can be found.
- [ ] Capture the cluster's gear, 4WD and MIL behaviour while logging.
- [ ] Note the bitrate and tap point on the Tacoma bus.
- [ ] Note how the Tacoma push-button start behaves (IG1, IG2, ST) so it can drive the BMW wake-up and starter.

## Bench: DDE and transmission

- [ ] Bench-boot the 6HP28 controller with only CAS and DDE. Record every complaint.
- [ ] Bench-boot the DDE with only CAS and the transmission controller. List every fault and match to a module.
- [ ] Work out what the DDE fault class values mean (compare codes with known behaviour, change one class byte on a bench DDE, watch fault memory).
- [ ] Confirm which E70 frames the DDE needs (0x0AA, 0x1D0 first) and whether 0x130 and 0x1A0 need checksums.
- [ ] Verify the PT-CAN termination plan with a multimeter (about 60 ohm).
- [ ] Wire and test terminal 15 wake-up from the Tacoma IG2 on the bench.

## Module decisions

- [ ] A/C: use the Tacoma A/C, or drive the compressor clutch from the DDE.
- [ ] Cruise control: on the DDE (needs the stalk translated to 0x194) or none.
- [ ] ACSM and EMF: confirm what, if anything, depends on them.
- [ ] What else the DDE takes from the JBE: brake lamp, alternator load, fuel level.

## Gateway and ESP32s

- [ ] Fill in the Tacoma/BMW gateway profile from the logs.
- [ ] Build the frames the BMW side needs from Toyota ABS/VSC: wheel speeds, vehicle speed, DSC status, torque demand.
- [ ] Build the Toyota gear frame for the cluster from transmission data.
- [ ] Shifter logic: brake interlock, debouncing, Sport and +/- bump shifts.
- [ ] Transfer-case controller: wheel-slip detection and PID clutch-pack control for the ATC700; 2WD / 4H / 4L dial.
- [ ] Run `pio run` on the gateway for the first time on real hardware.

## DDE calibration

- [ ] Mask the missing-module CAN timeout faults (Com_, DSM_ groups) in the XDF-mapped calibration.
- [ ] Fallback torque limits, vehicle-speed limits (VehV_), brake-switch plausibility (Brk_), fan and alternator faults (Fan_, Alt_).
- [ ] Pedal plausibility handling for the Toyota pedal, if going the firmware route.

## Mechanical

- [ ] Engine mounts (draft on paper first; vacuum mounts versus polyurethane).
- [ ] Custom baffled steel wet sump oil pan, clearing steering rack and front differential; remote oil filter plate.
- [ ] Fuel system: -8 AN suction with 100-micron pre-filters, -6 AN return with bypass regulator, mount the two Bosch 044 pumps.
- [ ] Decide on the 33 gal tank upgrade versus the stock 21.1 gal.
- [ ] Custom downpipe clearing firewall, frame rail and front driveshaft.
- [ ] Intercooler.
- [ ] Cooling upgrades.
- [ ] M57 pre-swap maintenance.
- [ ] Wiring harness for the standalone DDE.

## Housekeeping

- [ ] The EDC17CP09-Swap-Library history still contains the old flash dumps, and one of them holds the VIN. Rewrite the history (for example with git filter-repo) and force-push if that matters.
- [ ] Check that the swap XDF actually exists in EDC17CP09-Master-XDF-Library.
- [ ] Paste the missing future-phase / deferred-upgrades section of the Gemini export, if it exists, into the manifest.
