# Journal

Newest first.

## 2026-12-29

- Cruise: keep the factory Tacoma stalk and translate it to 0x194. New page [subsystems/15](subsystems/15-cruise-control.md).
- A/C: owner confirmed from a past repair that the E70 35d compressor is clutched. Added pressure cut-off as an open item and a capture list for a running E70 ([subsystems/13](subsystems/13-air-conditioning.md)).
- Recoding the vehicle order will not give basic climate controls; the DDE only needs the climate messages.

## 2026-12-30

- Read E70 35d and 2016 Tacoma wiring diagrams from the LEMON manuals. Added [e70-35d-dde-keep-depin](e70-35d-dde-keep-depin.md) and [tacoma-wiring](tacoma-wiring.md), and noted findings in the subsystem pages. Nothing verified on hardware. Later the same day added 4WD, shifter, grounds, power, cluster and brake wiring to [tacoma-wiring](tacoma-wiring.md).

## 2026-12-16 (latest)

- Researched which frames each side needs; written up in [gateway-frame-plan](gateway-frame-plan.md). BMW side is mostly emulation (CAS, DSC, KOMBI, GWS frames); Toyota side is mostly translation (RPM, coolant, pedal/torque, gear) plus ECM alive/network-management frames. New risk: the certification ECU also needs a hard-wired NE engine-speed pulse, and may block STAR without the ECM's "EFI code" exchange.
- Wrote detailed testing criteria in [testing](testing/README.md), phased for the real situation: the Tacoma stays whole and driven until swap day (in-vehicle captures and ECM-unplugged tests), and the E70 donor has no power and is being stripped (unpowered teardown checks, then bench-powered modules).

## 2026-12-16 (late night)

- **Decision: no CAS3.** Keeping it meant keeping the JBE and a private K-CAN stub; too much hassle. CAS3, JBE and K-CAN are dropped. The DDE and EGS get their immobiliser function removed by a flashing service (not documented here), with original flash backups kept off the repo.
- Reworked the repo around it: new [subsystems/06](subsystems/06-power-and-start.md) (KL15/15WUP relay from Tacoma IG, Tacoma STAR through an EGS P/N interlock to the BMW starter, gateway 0x130 terminal status if needed) and [subsystems/14](subsystems/14-immobiliser-and-security.md) (decision, requirements, hidden kill switch + key-gated relay coils). Removed the old CAS3 and no-CAS option pages. Updated pages 01, 05, 07, 08, 09, 12, 13, the subsystems index, README, modules and to-do.
- Security: the Tacoma ECM did the Toyota fuel/ignition blocking, so with it gone the smart key only controls Tacoma power modes. Baseline protection is a hidden kill switch on the BMW KL15/15WUP and starter relay coils, plus coils fed from a fob-gated Tacoma IG output.

## 2026-12-16 (night)

- Researched overseas M57 swaps; condensed in [overseas-swap-notes](overseas-swap-notes.md). Added to the subsystem pages: 15WUP is part of the BMW trunk, gateway loop rate (10 Hz faulted a 6HP26, 200 Hz fixed it), DDE after-run (do not cut KL30; kill switch on KL15), BMW dual brake-switch logic, reverse lamps from CAN, real E70 GWS as a fallback, ignition-relay fuel pump.
- Owner asked what happens without the CAS3, with the immobiliser removed in the DDE and EGS. Comparison written in [subsystems/14](subsystems/14-immobiliser-and-security.md). Not decided; plan is to bench both. How the removal is done is not documented in this repo.

## 2026-12-16 (evening)

- Targeted research on the subsystem unknowns, folded into the [subsystems](subsystems/README.md) pages. Main results (all still unverified):
  - CAS3 is on K-CAN plus a single-wire CAS-bus and reaches the DDE/EGS through the JBE. **Decision: keep the JBE**, with the CAS3 on a private K-CAN stub. Reverses the earlier "disable JBE" plan.
  - DDE pin analogy from the N57 EDC17CP09 (X20001 + 8-pin power, PT-CAN 19/20, no KL30 pin).
  - E70 selector: PT-CAN is the main path, LIN redundant and not cross-checked; likely ID 0x198.
  - A/C: on the E70 the IHKA and JBE drive the compressor control valve and the DDE only vetoes. The 35d compressor is clutched. Baseline changed to "Tacoma amplifier switches the clutch, DDE vetoes through a permit relay, XIAO #3 drives the control valve".
  - Tacoma: 4 CAN buses, ECM on Bus 2; the 4WD ECU needs shift position N over CAN; 3rd gen TL1-TL3 table recorded.
- Owner forked a community 3rd gen Tacoma DBC to [CAN_Decoding](https://github.com/th3cavalry/CAN_Decoding). Mapped it in [tacoma-can-map](tacoma-can-map.md). The 0x220 checksum note matches the standard Toyota checksum.

## 2026-12-16 (later)

- Researched every remaining subsystem and wrote a ground-floor baseline in [subsystems](subsystems/README.md): two-bus architecture, Toyota ABS/VSC to BMW, wheel speed, 4x4 dial and ATC700, DDE, CAS3, EGS power-up, Tacoma chassis integration, brake pedal, shifter interlock, pedal and fuel, controller allocation, A/C. Everything is unverified and untested.
- Controller plan: ESP32-CAN-X2 = gateway; XIAO #1 shifter, #2 transfer case, #3 Tacoma I/O (start bridge, brake monitor, A/C lock pulse), #4 bench sniffer, #5 spare; T-Beam Supreme = logger / GPS reference / LoRa telemetry only, out of the control path.
- Corrections to earlier notes:
  - The CAS3 produces KL15 and 15WUP, so Tacoma IG2 cannot drive KL15. The Tacoma start request is bridged to the CAS3 button input instead. README updated.
  - The Tacoma skid control ECU (not the ECM) makes SP1 and the meter speed. The A/C amplifier gets engine speed over CAN, not a 0-12 V wire. [how-it-works](how-it-works.md) section 6 is out of date on both points.
  - BMW E70 training material lists the PT-CAN terminators in the DSC and EMF. Both are gone in this build, so the trunk needs two 120 ohm terminators.
  - CAS3-to-EGS/DDE traffic may depend on the JBE. Bench test with and without it before deciding whether the JBE stays.
- Decision: DDE to control the A/C compressor. Open: donor compressor type (clutched or clutchless), DDE compressor output, Tacoma A/C amplifier lock-sensor signal.
- An AI-generated answer on the four biggest unknowns was reviewed. Termination claim confirmed; DDE pinout, VGSG connectors (two 8-pin vs 9/6/18-pin), CAS "K-CAN only" and wheel-speed scaling explanation kept as `unconfirmed` or rejected.

## 2026-12-16

- Researched the 2016 Tacoma automatic shifter and wrote a rough draft in [shifter](shifter.md). The lever is cable-driven. The park/neutral (range) switch is on the transmission and sends P/R/N/D to the ECM. The shifter itself only has the S, "+" and "-" contact switches plus the shift-lock solenoid.
- Decision: keep the Toyota range switch (84540-60050), remote-mount it on a bracket driven by the shift cable, and read it with a XIAO ESP32-S3 that plays the BMW selector. Everything in the draft is hypothetical: no wiring has been verified or bench-tested.
- Two AI-generated pin tables conflicted with the service manual on the shifter switch (T23) and range switch (P1) pin order. Only the manual's data is used; the rest is marked `unconfirmed`.
- Open: the real shifter connector layout (5-pin vs 12-pin descriptions disagree), whether the shifter has its own position output (console PRNDL lights follow the lever), and whether the 6HP28 EGS needs LIN as well as PT-CAN.

## 2026-12-12 (evening)

- Read the saved five-page SpoolStreet "e9x bench setup" thread end to end. Useful parts condensed in [e9x-bench-notes](e9x-bench-notes.md): bus layout and speeds, 15WUP is a plain 12 V, DSC needs it to appear on PT-CAN, alive-counter and checksum rules for 0x0A8/0x0A9/0x0AA, supply faults blocking coding. The CAS firmware, VIN editing and key cloning parts of the thread were deliberately not recorded (this build keeps the genuine CAS3 and keys).

## 2026-12-12 (later)

- Researched how the donor systems operate and wrote it up in [how-it-works](how-it-works.md): CAS3 start sequence, E70 selector and interlocks, transfer-case control, DDE-side dependencies, pedal signals, Tacoma meter inputs.
- Main findings: the 6HP28 EGS enforces the brake and park interlocks itself, so the shifter ESP32 should only report driver intent. The real selector uses PT-CAN and LIN. The ATC700 control unit takes a locking request from the DSC over PT-CAN, so there are two ways to handle it. The Tacoma meter wants speed on a hardwired input as well as CAN, and the A/C amplifier wants an RPM square wave.
- Gaps: no E70 frame layouts for the selector, no DSC-to-transfer-case message, no pinouts for the transfer-case control unit, no Tacoma CAN database. All are added to the to-do list as bench/capture items.
- Some forum and training-document sites were unreachable or needed logins; those were not worked around.

## 2026-12-12

- Shifter design clarified: a dedicated ESP32 reads the Toyota shifter position (believed to be hall sensors), translates it into what the BMW bus needs, and sends it out. The 6HP28's own controller stays. Added a to-do to identify the Toyota shifter's outputs before it is disconnected.
- Owner answers: the truck is off-road only but should still be comfortable; fueling is undecided (may keep the BMW fuel pump module to control the Bosch 044); the engine is the only M57 version used in the USA. Conflicts in the manifest updated to match.
- Merged a memory export from another assistant into [parts-manifest](parts-manifest.md): oiling, fuel, exhaust, pedal conditioning, push-button start, firmware scope.
- Created this repo to track the whole swap in one place.
- Reviewed a forwarded email from July 2026 with E9x bench, CAN and wiring-diagram links. The sites blocked automated access, so searched the open web for E9x CAN documentation and recorded the useful frames in [can-reference](can-reference.md).
- Pulled project context from earlier notes and chats into the docs here.

## 2026-12-11

- Gateway repo restructured into a generic engine plus one profile folder per swap. This swap has a skeleton profile (`bmw-m57_toyota-tacoma-3g`) marked experimental.
- Added vehicle files in the gateway repo for the X5 35d donor and the Tacoma, with a capture worksheet for logging both buses.
- Drafted the module list in the swap library (one file per donor module) and marked everything untested. Found six CAN-related DDE fault codes in the dump's fault table. Class-byte meanings still unknown.
- Removed the dumps and XDF from the swap library, renamed it from the EWS-delete repo, and rewrote its README around standalone operation.
- Decision: the CAS stays because the 6HP28 needs it. DDE will be made standalone by neutralising faults for missing modules.
- Decision: shifter and transfer-case control go on ESP32s, wheel speed / ABS / TC translated to the BMW bus by the gateway.

## Earlier (2026)

- Chose to swap an M57 into the 3rd gen Tacoma. Early wiring options included aftermarket ECUs; the plan later settled on the donor DDE.
- Nov 2026: reviewed Tacoma engine logs as a baseline (see [vehicles](vehicles.md)).
