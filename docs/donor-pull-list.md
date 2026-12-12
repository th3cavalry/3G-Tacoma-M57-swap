# Donor pull list

What to take out of the E70 donor before it is scrapped, for this build. The base list comes from a vendor's M57/N57 swap guide (Magnetic Motorsports, saved by the owner, Dec 2026), which is written for mounting an M57 behind a generic standalone harness. This build is different in two ways, so the list is adjusted: the CAS3 and keys stay, and the BMW selector, DSC and transfer-case controller are useful to keep for bench logging. Everything here is `untested`; the guide is a vendor's checklist, not a BMW document.

General rules from the guide that apply: keep every donor part until the swap runs; where a wire has no plug at the far end, cut it as long as possible; unplug at the part, cut toward the body loom. Label each connector before cutting and photograph the harness routing.

## Engine and ancillaries

- Complete engine with turbo, boost solenoid, vacuum canister, both manifolds, sump, EGR parts and all fuel-injection parts and lines.
- Alternator, power-steering pump with high-pressure line, pulley and belt (the guide says keep the factory pulley and belt for relocation brackets), A/C compressor only if keeping A/C, fan and viscous hub only if not using electric fans.
- Flex plate and sandwich plate (leave on the donor until fitting), starter and main starter cable (unbolt at the starter, cut long at the battery or junction end), dipstick and tube, engine-side mounts and brackets.
- Check that the starter matches the adapter plate before scrapping the donor; the guide says an E70 starter may be needed.

## Engine electrical

- DDE (our donor is DDE7.3 / EDC17CP09; the guide's "two large plugs = DDE5/6" note does not describe ours, so ignore that sorting rule). The guide describes M57N2 pump control as CAN-based and says to run it from an ignition feed; that is the same EKP question as in [todo](todo.md).
- Complete engine harness, the DDE "A" plug with it, and the body-side "B" plug with as much harness as possible, cut long. Wreckers usually scrap this part; ask for it.
- Main (DDE) relay and its loom, glow-plug control module, MAF sensor and housing, engine earth straps, E-box fuses and relays.
- The guide notes MAF pin 1 needs 12 V on some models, and that the main relay is often built into the engine harness on autos (cut its feeds long).
- Main relay power-hold: the DDE needs to stay powered about 20-30 seconds after key-off (guide). Our wiring has to do this; the CAS normally controls it. `untested`
- CAN termination: expect about 60 ohm across CAN-H and CAN-L with power off (guide). Matches our PT-CAN plan.

## Cabin electrical (adjusted for this build)

From the guide: accelerator pedal with plug, brake light switch (dual NO/NC, with plug; the ECU needs both signals for the automatic and cruise control), OBD port with its wires cut long, ignition switch/key.

Added or changed for this build:
- **CAS3 and all keys**, with its connector, the key slot or reader, the start-stop button (or its connector and wiring) and antennas. The guide treats these as removable; we keep them because the 6HP28 needs the CAS. Take every key that goes with this donor.
- **Instrument cluster (KOMBI)** and its connector: a scrap-bench status indicator, and a way to see the system's state during bench work.
- **Junction box (JBE) with connectors**, even though we will not fit it: it is the PT-CAN to K-CAN bridge on the donor, useful for working out what the CAS and DDE expect between them.
- **Pedal** with plug (already in the guide). Also note the pedal's connector pin numbers on the harness before cutting.

## Transmission (ZF 6HP28)

From the guide: gearbox with torque converter, shifter assembly and harness, transmission harness and gearbox plug (the guide mentions two black connectors at the far end), cooler lines, crossmember and mount. The guide says the gearbox code must end in X (6HP26X/28X) for the AWD adapters and that on M57N2 donors the mechatronic stays in the box with a separate TCU; for ours the mechatronic and its GS19D controller both stay with the gearbox.

Added for this build:
- **Electric gear selector (GWS) with its plug and harness**, even though a Toyota shifter will be used: it is the best way to log the real selector frames (0x192 and 0x198 candidates) and what the controller sends back to light its LEDs. See [how-it-works](how-it-works.md).
- The emergency park-release tool or handle (stored in the cup-holder area of the donor), for when the truck has to be moved without power.

## Transfer case and stability control

- ATC700 transfer case with its actuator motor, motor Hall sensor wiring and the **coding resistor** on the case. The guide says the BMW transfer case is generally not needed for its swaps; ours is, so keep everything attached to it.
- **Transfer-case control unit (VGSG)** with both its connectors. On the E70 it sits under the left luggage-compartment floor next to the battery. Keep it even if the plan is an ESP32 driver: the DSC-to-VGSG messages are still undocumented and the unit is the only way to capture them.
- **DSC unit** with connectors and the wheel-speed sensor leads, for the same reason. Check whether the donor car is still alive enough to log its PT-CAN before it is dismantled.
- Propshafts and front diff: not in the guide, check fit against the Tacoma before committing.

## Fuel

- Electric fuel pump with hanger and plug, plus harness length. Keep the **EKP module** with its connector (pending the decision on whether it stays; see [todo](todo.md)).
- Fuel filter, housing and heater; quick-connect line ends (cut fuel lines long behind the fittings).

## Intake, exhaust, cooling (optional)

- Intercooler and boost pipes, airbox, downpipe/cat/DPF (useful for measuring), radiator, hoses and expansion tank with its level sensor plug.

## Not taking from the guide

The guide recommends removing the engine controller and the CAS/EWS from the donor and bypassing the immobiliser. This build does not do that: the CAS3, keys and DDE stay matched and stay with the engine and gearbox. Nothing about immobiliser bypass is recorded in this repo.

## Before the donor is gone

- [ ] If any part of the donor can still be powered, log its PT-CAN with CAS, DDE, DSC, EGS and the cluster alive. Mark the log with what you did (selector moves, brake press, key on/off).
- [ ] Photograph every connector face, pin numbers and the harness route.
- [ ] Bag and tag all fasteners and brackets by location.
- [ ] Keep VIN-bearing paperwork and donor titles safe; the repo must never carry the VIN.
