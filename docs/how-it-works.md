# How the donor systems work

Research notes on how each BMW system behaves in the donor car, and what that means for this swap. Sources are BMW training material (ST605 E70, ST036 X5 xDrive), a reverse-engineering write-up of the F-series gear selector, forum threads and the Toyota repair manual. Labels: `listed` = stated in a published source, `analogy` = from a different chassis (E9x, F-series), `untested` = our inference, not tried. Nothing here is `verified`.

Scope note: this repo uses the genuine donor CAS3 and keys. Nothing here covers immobilizer bypass, emulation or key handling.

## 1. Start sequence (CAS3)

- `listed` Start/Stop does not start the engine directly; it steps terminal status and issues a start request. With an automatic, pressing it while the brake is down tries to start; without the brake it steps terminals (15, R, 30, R, 15).
- `listed` Start enable lives in CAS3, combined with the DME/DDE and the brake light switch. The DDE handles injection enable. The line A_S_Start tells the CAS the DDE is ready; if the engine does not start (for example a PT-CAN fault) that line ends the attempt.
- `listed` CAS3 drives KL15, KL15 WUP (wake-up line for PT-CAN modules), KL30g and the starter (KL50). CAS3 talks to the DDE over its own bus and K-CAN, and the junction box (JBE) gateways to PT-CAN. CAS3 also sends individual codes to the transmission controller, which then enables gearbox functions.
- `analogy` Reports on E-series engine swaps show crank-no-start when DDE and CAS lose their pairing; the DDE logs EWS interface faults in that case.

**Swap implications**
- The Tacoma IG2 (or a relay) must raise KL15 and KL15 WUP, and the Tacoma start signal must drive the CAS start request. Needs a bench test with only CAS, DDE and 6HP28 powered. `untested`
- The JBE is not in the truck. Something has to carry CAS-to-DDE traffic that the JBE normally bridges (CAS reaches the DDE via K-CAN + JBE). Work out on the bench what path the CAS and DDE actually use. `untested`
- Brake light switch signal must reach the CAS. `untested`

## 2. Gear selector (GWS) and the 6HP28

**E70 selector** (`listed`, ST605):
- Monostable electric lever. Position is read with Hall sensors (seven on the longitudinal axis, four on the transverse axis). Park is a button on the lever.
- Position goes to the transmission controller (EGS) over both PT-CAN and LIN, so the EGS still gets it if one fails. Messages are "gear selector lever operation" (GWS to EGS) and "display gearbox data" (EGS to GWS, drives the LEDs).
- Wake-up: the GWS wakes from a high level on the PT-CAN wake-up line and cannot wake the bus itself.
- Interlocks: brake required to engage a drive range from P or N; unlock button needed to leave P or enter R; above 5 km/h D or R can be engaged from N without the brake. Park engages below 2 km/h and automatically when the engine is switched off with N not selected.
- Park is applied by the transmission, not the lever. The EGS engages park when at least one P signal is confirmed and speed conditions are met.
- Emergency release of park is mechanical (tool in the cup holder area).

**What this means for the Toyota-shifter ESP32** `untested`
- The ESP32 plays the GWS toward the 6HP28's EGS: it sends "lever operation" frames and should consume the EGS's "gearbox data" frames to know the engaged range.
- Because the real GWS uses PT-CAN plus LIN, check whether the EGS in the 6HP28 expects the LIN path too, or accepts PT-CAN alone. Bench question.
- The EGS has its own logic for brake interlock and park conditions, so the ESP32 should not invent those; it should report what the driver asked for and let the EGS decide. It still needs to keep sending alive counters.
- The Toyota shifter reading (Hall? voltage per range?) remains open. Older Tacoma range switches output battery voltage per position; 2016 is unconfirmed. Measure before pulling it.

**F-series GWS reverse engineering (analogy, not E70)** `analogy`
- A project on an F20 GWS found the transmission-side frame 0x3FD with CRC8 (poly 0x1D, init 0, xor 0x53) over bytes 1-4, a rolling counter in byte 1 that must skip 0xF, and the displayed range in byte 2. The GWS reply 0x197 has CRC8 over bytes 1-3, a 4-bit counter, lever position in byte 2 and park button state in byte 3. The GWS also logs faults if it misses terminal-status, brightness or time messages.
- Lessons that likely carry over: get CRC and counter rules exactly right, expect invalid-counter values to be rejected, and use the diagnostic fault codes as feedback to find hidden required frames. E70 IDs will differ (our notes have 0x192/0x198/0x1D2); capture them.

**What the 6HP28 needs from the engine side**
- `analogy` Third-party 6HP swaps (Audi, Ford) report that the transmission leaves limp mode only when the engine controller sends the torque and version messages it expects, plus accelerator pedal data. In our case the DDE is the real BMW engine controller, so these should be native. `untested`
- `listed` The EGS sends a torque request pulse to engine management during shifts, negative on upshifts, positive on coasting downshifts. The DDE must be able to honour it.
- `listed` DDE-to-EGS data and DSC data (wheel speeds, vehicle speed) feed shift logic. Wheel/vehicle speed is something the Tacoma ABS provides, via the gateway.
- `listed` A BMW TSB says that with EWS4 the transmission mechatronic is part of the vehicle's security system. Keeping the donor CAS3 and transmission together (same donor) is therefore important.

## 3. Transfer case (ATC700 / xDrive)

- `listed` The ATC700 uses a multi-disc clutch loaded by a DC servomotor with a worm gear, disc cam and ball ramps, power to the front axle by chain. A Hall sensor in the motor reports shaft position and speed. A coding resistor on the case tells the control unit which torque map to use; it is read at every engine start.
- `listed` In the car the control unit (VGSG/VTG) is on PT-CAN. The DSC unit computes the clutch locking request from wheel speeds, steering angle, yaw, lateral acceleration and engine data, and sends it to the VGSG. The VGSG sends back the locking value it actually set. It also keeps a stored wear model.
- `listed` With DSC missing, the VGSG has a built-in limp mode with only pre-control and traction-slip control, substituting calculated wheel speeds. Warning lamp and gong in the car.
- `listed` Reference run at each ignition-off: the unit fully engages and disengages the clutch once and reads motor current to find travel limits.
- Connectors on the unit: 9-pin (unused), 6-pin and 18-pin. Pinout not found.

**Swap implications** `untested`
- Our plan (ESP32 with custom wheel-slip logic and PID) replaces the VGSG and drives the servomotor directly. Then we need: motor H-bridge with current sensing, the motor Hall sensor input, the coding resistor (leave it with the case; read it only if we want BMW torque maps), and our own reference run and travel limits.
- Alternative worth keeping open: keep the VGSG and have the ESP32 play the DSC, sending it a locking request. Would reuse BMW's wear and thermal protection. The DSC-to-VGSG message layout is not documented in anything found; it would have to be captured.
- Dial mapping stays: 2WD = open, 4H = sport mode, 4L = factory AWD (per notes).

## 4. Engine side (DDE7.3 / EDC17CP09)

- `listed` Cluster-bound data (RPM in 0x0AA, coolant 0x1D0, and others) comes from the DDE. Forum bench work on an E9x suggests the cluster needs a terminal-status frame to stay awake and the JBE passes most messages between buses without changing them. `analogy`
- `listed` In the E70, the heating/AC unit also consumes DDE messages (0x1D0, 0xAA, 0x1B6, 0x3B3) and DSC messages (0x1A0, 0x19E). Faults in the donor car show which module expects which frame. We do not need the donor HVAC, so these only matter if the module stays.
- `analogy` Third-party ECU projects needed 0x0A8 (torque and clutch/brake status), 0x308, 0x332 and 0x0BA with correct checksums to quiet DSC and starter-inhibit faults. Our DDE is native, so the useful part is the reverse: the DDE listens for frames from DSC, EGS, CAS, KOMBI and IHKA, and those are what the gateway or the DDE calibration must cover.
- The DDE fault table has six CAN-related codes already matched (see [modules](modules.md)). Plan unchanged: mask the Com_/DSM_ timeouts in the calibration.
- `listed` Fuel: the E9x-family electric pump is controlled by the EKP over CAN (0x335 in our notes). A transmit-side fault 49B8 follows if the status is missing. Keeping the EKP is the simplest way to keep the DDE satisfied; replacing it with a relay means masking 49B8.

## 5. Accelerator pedal

- `listed` BMW pedal modules use two Hall tracks, the second at half the voltage of the first, to detect shorts. Exact E70 values are not confirmed (older pedals: track 1 about 0.5-4.5 V, track 2 about 0.5-2.0 V).
- `listed` Toyota pedals (VPA and VPA2) also use two Hall tracks, offset rather than halved (one Toyota example: VPA starts near 0.8 V, VPA2 near 1.6 V, both rising to about 4 V and 5 V). 2016 Tacoma values: read from the truck before removing the pedal.
- Conclusion `untested`: both are linear, so a conditioner (gain and offset per track, with the 2:1 relation for the BMW second track) works in principle. The firmware route avoids hardware but means changing plausibility checks in the DDE.

## 6. Tacoma side

- `listed` On 2011+ Tacomas the combination meter is on CAN but still needs vehicle speed on its hardwired SP1 input (0-12 V) as well as over CAN. The meter then retransmits speed to other modules. The A/C amplifier reads engine speed from a 0-12 V square wave from the ECM, even where the meter also gets RPM over CAN.
- Implication `untested`: with the ECM gone, we must generate (a) an RPM square wave for the A/C amplifier, (b) whatever the meter wants for RPM over CAN, (c) speed on both SP1 and CAN. Confirm on a 2016 with a scope.
- `listed` Public decoding for 3rd-gen Tacoma CAN is thin. Toyota's other models are in openpilot's DBC set, but no Tacoma file was found. We must capture our own (see [todo](todo.md)).

## 7. What is still unknown

- E70 frame IDs and byte layouts for GWS, EGS, DSC and the CAS-to-DDE path (all need a bench capture).
- Whether the EGS accepts PT-CAN alone from the selector.
- DSC-to-VGSG message layout.
- VGSG pinout and ATC700 motor/sensor pinout.
- Toyota shifter type and pinout; 2016 Tacoma pedal voltages.
- Which Toyota frames the cluster needs once the ECM is removed.

## 8. Source index

See [research-sources](research-sources.md), section "BMW training material and teardown references".
