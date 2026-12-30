# To do

Ordered roughly by when it blocks something. Every test has detailed criteria in [testing](testing/README.md); log results in [testing/results](testing/results.md). The order for proving subsystems one at a time is in [subsystems/README](subsystems/README.md#order-of-proof-one-subsystem-at-a-time).

## Decisions that unblock other work

- [ ] Fueling: keep the BMW fuel pump module (EKP) to control the Bosch 044 pump, or drop it and handle fault 49B8 another way.
- [ ] Accelerator pedal: mount the BMW pedal (subsystems baseline), change the DDE firmware to accept the Toyota pedal, or build the signal-conditioner board.
- [ ] Which of the two drivetrains is for install and which is for the bench.
- [ ] Transfer case: replace the VGSG with our own motor driver, or keep it and have an ESP32 play the DSC (see [how-it-works](how-it-works.md), [subsystems/04](subsystems/04-4x4-and-atc700.md)).
- [ ] 4WD: keep the Tacoma 4WD ECU and emulate its transfer actuator (baseline), or remove it.
- [x] CAS3 / JBE: **dropped** (2026-12-16). See [subsystems/14](subsystems/14-immobiliser-and-security.md).
- [ ] Pick the flashing service for DDE7.3 and GS19D immobiliser removal; confirm both are supported; keep original backups off the repo.

## Before the 2GR comes out (testing phase A)

- [ ] Run tests A-1 to A-12 in [testing/A-tacoma-in-vehicle](testing/A-tacoma-in-vehicle.md). A-1, A-3, A-5 and A-6 are the critical ones.

- [ ] Log the stock Tacoma CAN bus: key on, idle, rev, warm-up, driving, A/C on and off, every gear, 2H/4H/4L, VSC off, brake, cruise. Include a run with traction control active so the torque-cut request can be found.
- [ ] Capture the cluster's gear, 4WD and MIL behaviour while logging.
- [ ] Note the bitrate and tap point on the Tacoma bus.
- [ ] Note how the Tacoma push-button start behaves (ACC, IG1, IG2, STAR) so it can drive the BMW KL15 relay and starter ([subsystems/06](subsystems/06-power-and-start.md)).
- [ ] With the truck intact, unplug the ECM and check whether the button still produces STAR.
- [ ] Identify the Toyota shifter's outputs before it is disconnected (see [shifter](shifter.md) bench checklist), including the range-switch unplug test.
- [ ] Measure the Tacoma pedal's VPA and VPA2 at rest and full travel.
- [ ] Scope the A/C compressor lock sensor at idle and 2,000 rpm.
- [ ] Unplug the ECM with the truck intact and read codes in every Toyota module.
- [ ] Confirm STP and ST1- at the ECM connector.

From the 2026-12-30 wiring read:

- [ ] Meter E70 fuse 3 and DDE X20002 4/6/8: the diagram labels the feed "hot at all times".
- [ ] Check starter solenoid current against the Tacoma AM2 1 30 A fuse.
- [ ] Check BMW alternator rating against the 140 A ALT fuse and cable.
- [ ] Measure Tacoma CAN DLC3 6-14 with the ECM plugged in and unplugged.
- [ ] Meter both stop lamp switch contacts on the truck.
- [ ] Plan a new home for ground point ED before the 2GR comes out.
- [ ] Plumb the vacuum brake booster to the M57 vacuum pump; check the warning switch stays off at idle.
- [ ] Stand-ins for the meter's oil pressure and oil level switches.
- [ ] Meter compressor valve pins 3 and 1 against 2 on the donor.

## Bench: DDE and transmission

- [ ] After immobiliser removal: bench-boot DDE + 6HP28 controller on a terminated PT-CAN with a KL15/15WUP relay. Record every complaint, then add a synthetic 0x130 (and 0x2FC) and compare.
- [ ] Work out what the DDE fault class values mean (compare codes with known behaviour, change one class byte on a bench DDE, watch fault memory).
- [ ] Confirm which E70 frames the DDE needs (0x0AA, 0x1D0 first) and whether 0x130 and 0x1A0 need checksums.
- [ ] Terminate the bench PT-CAN with two 120 ohm resistors (DSC and EMF, which hold them in the car, are gone); verify about 60 ohm.
- [ ] Wire and test the KL15 / 15WUP relay, the STAR + P/N starter path and the hidden kill switch on the bench.
- [ ] Capture a real 0x130 (terminal status) from an E70 with a CAS, if one is available, to build the gateway template.
- [ ] Find which CAS/EWS faults the DDE logs without a CAS and add them to the swap library masks.
- [ ] Test whether the 6HP28 EGS accepts selector input over PT-CAN alone (the real lever also uses LIN).
- [ ] Capture the EGS display/gearbox-data frames and the selector frames with a donor lever, if one can be borrowed, to confirm 0x192/0x198/0x1D2.
- [ ] Capture the DSC-to-transfer-case frame on a donor car, if the transfer-case-keeps-VGSG option is considered.
- [ ] Count and photograph VGSG / ATC700 connectors (9/6/18-pin vs two 8-pin conflict).
- [ ] Find the DDE7.3 pinout (connector views for the E70 M57 DDE) and ohm the donor harness.

## Module decisions

- [ ] A/C: Tacoma amplifier switches the clutch, DDE vetoes, XIAO #3 drives the valve. Still to find: DDE release frame, valve PWM, pressure cut-off, lock-sensor emulation ([subsystems/13](subsystems/13-air-conditioning.md)).
- [ ] Cruise control (decided: keep the Tacoma stalk): translate to 0x194 and prove brake cancel ([subsystems/15](subsystems/15-cruise-control.md)).
- [ ] ACSM and EMF: confirm what, if anything, depends on them.
- [ ] What else the DDE takes from the JBE: brake lamp, alternator load, fuel level.

## Gateway and ESP32s

- [ ] Fill in the Tacoma/BMW gateway profile from the logs.
- [ ] Build the frames the BMW side needs from Toyota ABS/VSC: wheel speeds, vehicle speed, DSC status, torque demand.
- [ ] Build the Toyota frames the meter, skid ECU, 4WD ECU and A/C amplifier need from DDE/EGS data (engine speed, coolant, torque, throttle, shift position, MIL).
- [ ] Shifter ESP32 (XIAO #1): see [shifter](shifter.md) and [subsystems/10](subsystems/10-shifter-brake-interlock.md).
- [ ] Transfer-case controller (XIAO #2): see [subsystems/04](subsystems/04-4x4-and-atc700.md); switch to native TWAI, 3.3 V current sensor, add an I/O expander.
- [ ] Tacoma I/O node (XIAO #3): KL15/start sensing, optional start gate, brake monitor, A/C control valve PWM and lock pulse.
- [ ] Gateway: 0x130 terminal status (and 0x2FC if needed) on PT-CAN, only if the bench shows the EGS/DDE want them.
- [ ] Automotive power front-end for each XIAO ([subsystems/12](subsystems/12-controller-allocation.md)).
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
- [ ] ATF cooler with thermostat for the 6HP28.
- [ ] Remote-mount bracket for the Toyota range switch on the shift cable.
- [ ] M57 pre-swap maintenance.
- [ ] Wiring harness for the standalone DDE, BMW fuse/relay box, ECM-connector pigtail ([subsystems/08](subsystems/08-tacoma-chassis-integration.md)).

## Housekeeping

- [ ] The EDC17CP09-Swap-Library history still contains the old flash dumps, and one of them holds the VIN. Rewrite the history (for example with git filter-repo) and force-push if that matters.
- [ ] Check that the swap XDF actually exists in EDC17CP09-Master-XDF-Library.
- [ ] Paste the missing future-phase / deferred-upgrades section of the Gemini export, if it exists, into the manifest.
- [ ] Update [can-reference](can-reference.md) with the frames noted in [how-it-works](how-it-works.md) once bench-verified.
- [ ] Fix [how-it-works](how-it-works.md) section 6 (SP1 comes from the skid ECU; A/C engine speed is over CAN) and section 1 (CAS3 start sequence no longer applies; no CAS3 in the build).
- [ ] Update [shifter](shifter.md) power section (KL15 now comes from the BMW KL15 relay, not a CAS).
