# To do

Ordered roughly by when it blocks something.

## Before the 2GR comes out

- [ ] Log the stock Tacoma CAN bus: key on, idle, warm-up, driving. Include a run with traction control active so the torque-cut request can be found.
- [ ] Capture the cluster's gear, 4WD and MIL behaviour while logging.
- [ ] Note the bitrate and tap point on the Tacoma bus.

## Bench: DDE and EGS

- [ ] Bench-boot the EGS with only CAS and DDE. Record every complaint.
- [ ] Bench-boot the DDE with only CAS and EGS. List every fault and match to a module.
- [ ] Work out what the DDE fault class values mean (compare codes with known behaviour, change one class byte on a bench DDE, watch fault memory).
- [ ] Confirm which E70 frames the DDE needs (0x0AA, 0x1D0 first) and whether 0x130 and 0x1A0 need checksums.
- [ ] Verify the PT-CAN termination plan with a multimeter (about 60 ohm).

## Module decisions

- [ ] EKP fuel pump: keep the BMW pump module or handle fault 49B8 another way.
- [ ] A/C: use the Tacoma A/C, or drive the compressor clutch from the DDE.
- [ ] Cruise control: on the DDE (needs the stalk translated to 0x194) or none.
- [ ] ACSM and EMF: confirm what, if anything, depends on them.
- [ ] What else the DDE takes from the JBE: brake lamp, alternator load, fuel level.

## Gateway and ESP32s

- [ ] Fill in the Tacoma/BMW gateway profile from the logs.
- [ ] Build the frames the BMW side needs from Toyota ABS/VSC: wheel speeds, vehicle speed, DSC status, torque demand.
- [ ] Build the Toyota gear frame for the cluster from EGS data.
- [ ] Shifter ESP32 (Toyota shifter to BMW selector emulation).
- [ ] Transfer-case ESP32 for the 2WD / 4H / 4L dial.
- [ ] Run `pio run` on the gateway for the first time on real hardware.

## Mechanical

- [ ] Engine mounts.
- [ ] Intercooler.
- [ ] Cooling upgrades.
- [ ] M57 pre-swap maintenance.
- [ ] Wiring harness for the standalone DDE.

## Housekeeping

- [ ] The EDC17CP09-Swap-Library history still contains the old flash dumps, and one of them holds the VIN. Rewrite the history (for example with git filter-repo) and force-push if that matters.
- [ ] Check that the swap XDF actually exists in EDC17CP09-Master-XDF-Library.
