# To do

Ordered roughly by when it blocks something.

## Decisions that unblock other work

- [ ] Fueling: keep the BMW fuel pump module (EKP) to control the Bosch 044 pump, or drop it and handle fault 49B8 another way.
- [ ] Accelerator pedal: change the DDE firmware to accept the Toyota pedal (preferred in the notes), or finish and build the signal-conditioner board.
- [ ] Which of the two drivetrains is for install and which is for the bench.
- [ ] Transfer case: replace the VGSG with our own motor driver, or keep it and have an ESP32 play the DSC (see [how-it-works](how-it-works.md)).

## Before the 2GR comes out

- [ ] Log the stock Tacoma CAN bus: key on, idle, warm-up, driving. Include a run with traction control active so the torque-cut request can be found.
- [ ] Capture the cluster's gear, 4WD and MIL behaviour while logging.
- [ ] Note the bitrate and tap point on the Tacoma bus.
- [ ] Note how the Tacoma push-button start behaves (IG1, IG2, ST) so it can drive the BMW wake-up and starter.
- [ ] Identify the Toyota shifter's outputs before it is disconnected: confirm hall sensors (or whatever it uses), connector pinout, supply voltage, signal type (analog, digital or PWM), and the value for each of P, R, N, D, Sport and +/-.
- [ ] Measure the Tacoma pedal's VPA and VPA2 at rest and full travel.
- [ ] Scope the signals the meter and A/C amplifier get from the ECM: engine-speed square wave, SP1 vehicle speed. Note which ECM outputs the cluster needs to stop complaining.

## Bench: DDE and transmission

- [ ] Bench-boot the 6HP28 controller with only CAS and DDE. Record every complaint.
- [ ] Bench-boot the DDE with only CAS and the transmission controller. List every fault and match to a module.
- [ ] Work out what the DDE fault class values mean (compare codes with known behaviour, change one class byte on a bench DDE, watch fault memory).
- [ ] Confirm which E70 frames the DDE needs (0x0AA, 0x1D0 first) and whether 0x130 and 0x1A0 need checksums.
- [ ] Verify the PT-CAN termination plan with a multimeter (about 60 ohm).
- [ ] Wire and test terminal 15 wake-up from the Tacoma IG2 on the bench.
- [ ] Find the path between CAS and DDE with the JBE missing (CAS bus / K-CAN / PT-CAN) and what has to replace it.
- [ ] Test whether the 6HP28 EGS accepts selector input over PT-CAN alone (the real lever also uses LIN).
- [ ] Capture the EGS display/gearbox-data frames and the selector frames with a donor lever, if one can be borrowed, to confirm 0x192/0x198/0x1D2.
- [ ] Capture the DSC-to-transfer-case frame on a donor car, if the transfer-case-keeps-VGSG option is considered.

## Module decisions

- [ ] A/C: use the Tacoma A/C, or drive the compressor clutch from the DDE.
- [ ] Cruise control: on the DDE (needs the stalk translated to 0x194) or none.
- [ ] ACSM and EMF: confirm what, if anything, depends on them.
- [ ] What else the DDE takes from the JBE: brake lamp, alternator load, fuel level.

## Gateway and ESP32s

- [ ] Fill in the Tacoma/BMW gateway profile from the logs.
- [ ] Build the frames the BMW side needs from Toyota ABS/VSC: wheel speeds, vehicle speed, DSC status, torque demand.
- [ ] Build the Toyota gear frame for the cluster from transmission data.
- [ ] Generate the Toyota-side analog outputs the cluster/A/C amplifier need (RPM square wave, SP1 speed).
- [ ] Shifter ESP32: read the Toyota shifter, map positions to BMW selector frames, report what the driver asked for and let the EGS enforce interlocks, keep counters/CRC correct, debouncing, Sport and +/- bump shifts; verify frames 0x192 and 0x198 on an E70 (log the selector on a bench or donor car if possible).
- [ ] Transfer-case controller: wheel-slip detection and PID clutch-pack control for the ATC700; motor H-bridge with current sensing, motor Hall input, reference run at shutdown; 2WD / 4H / 4L dial.
- [ ] Run `pio run` on the gateway for the first time on real hardware.

## DDE calibration

- [ ] Mask the missing-module CAN timeout faults (Com_, DSM_ groups) in the XDF-mapped calibration.
- [ ] Fallback torque limits, vehicle-speed limits (VehV_), brake-switch plausibility (Brk_), fan and alternator faults (Fan_, Alt_).
- [ ] Pedal plausibility handling for the Toyota pedal, if going the firmware route.

## Mechanical

- [ ] Engine mounts (draft on paper first; vacuum mounts versus polyurethane, with comfort in mind).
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
- [ ] Update [can-reference](can-reference.md) with the frames noted in [how-it-works](how-it-works.md) once bench-verified.
