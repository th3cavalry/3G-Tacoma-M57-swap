# Build plan

Everything here is planning-stage. Nothing has been bench-tested.

## Goal

Put the BMW M57 diesel drivetrain from a 2011 X5 35d into a 2016 Tacoma TRD Sport 4x4 as an off-road-only Baja / trophy sand dune race truck that is still comfortable to be in. Emissions compliance is not needed. The donor is already DPF/EGR deleted and tuned.

## Hardware

| Part | Plan |
|---|---|
| Engine | The US-market BMW M57 from the donor X5 (the only M57 version used in the USA) |
| ECU | Donor DDE7.3 (Bosch EDC17CP09), run standalone |
| Transmission | BMW ZF 6HP28 with its controller, replacing the stock Toyota automatic for strength |
| Transfer case | BMW ATC700 from the donor, controlled by an ESP32 |
| Immobilizer module | CAS from the donor, kept. The 6HP28 needs it to shift out of park. The DDE, engine, trans, transfer case and CAS are all from the same donor (married) |
| Shifter | Toyota shifter read by an ESP32 that emulates the BMW side toward the transmission controller |
| Fuel | Undecided. Option: keep the BMW fuel pump module and have it control the external Bosch 044 pump |
| Gateway | Autosport Labs ESP32-CAN-X2 (dual CAN) running the [ESP32-S3-CANBUS-Gateway](https://github.com/th3cavalry/ESP32-S3-CANBUS-Gateway) firmware |
| Toyota ECM | Removed |

## Network design

- The Tacoma CAN network stays as it is, apart from the ECM being gone.
- The BMW parts get their own CAN trunk (PT-CAN style) with the gateway in the middle.
- The gateway is the only device on both networks.
- Wheel speed, ABS and traction control (including engine torque cut) are translated from the Tacoma modules onto the BMW bus so the DDE, transmission and transfer case behave as in the factory car.
- Each removed BMW module is handled individually, so anyone reusing the work can keep the modules they still use.

### Emulate or ignore

For every donor module that is not in the truck:

1. **Emulate it.** The gateway or an ESP32 sends the frames the DDE/transmission expects.
2. **Ignore it.** The DDE is modified so a missing message does not store a fault or cause limp mode. This is preferred where possible because it leaves fewer parts that can fail.

The DDE can be modified (see the XDF library). The transmission controller and CAS are not being modified, so whatever they need from missing modules (mainly DSC speed/status and terminal status) must be supplied.

### Shifter

The Toyota shifter position is read by its own ESP32, which emulates the BMW side toward the 6HP28 controller (brake interlock, debouncing, Sport and +/- bump shifts). The cluster's gear indicator comes from the transmission's gear frame, translated to a Toyota frame by the gateway. An earlier note suggests 0x3BC as the lead for the Toyota gear frame; that is unconfirmed. The owner's wording was "emulating the BMW EGS"; this plan reads it as emulating the selector, with the GS19D staying in place. Confirm.

### Transfer case

The Tacoma 2WD / 4H / 4L dial is read by an ESP32 that controls the ATC700 (there is a separate ATC700 controller repo for this):

| Dial | ATC700 behaviour |
|---|---|
| 2WD | 2WD |
| 4H | Mimic xDrive sport mode |
| 4L | Mimic factory AWD |

The transfer-case logic needs front and rear wheel speeds, which the gateway must build from the Toyota ABS.

### PT-CAN termination

In the E70 the terminating resistors are reported to sit in the DSC and the park brake module (EMF), not in the DDE or EGS. With both gone, the BMW trunk has no termination. Plan: leave the gateway's built-in 120 ohm on at one end and add 120 ohm at the far end. Expect about 60 ohm between CAN-H and CAN-L with power off. `untested`

## Work order

1. Log the stock Tacoma before the 2GR comes out (see [todo](todo.md)).
2. Bench-boot the transmission controller with only CAS and DDE connected. Note every complaint.
3. Bench-boot the DDE with only CAS and the transmission controller connected. List every fault it logs and match each to a module.
4. Disable or supply each, one at a time, testing as you go.
5. Build the gateway profile from the logs.

## Mechanical items still open

- Custom engine mounts (nothing off the shelf). Comfort counts, so weigh vacuum mounts against polyurethane. Resources noted: ASLMods and McKinnon's Cruisers.
- Fueling approach (see Hardware).
- Intercooler fabrication.
- Cooling system upgrades.
- M57 pre-swap preventative maintenance.
- Wiring harness integration for the standalone DDE.

## Considered and dropped, or superseded

- **Aftermarket ECU** (Haltech, Megasquirt, Fusion Fab CAN harnesses): looked at early on. The current plan keeps the BMW DDE and runs it standalone.
- **Keeping the Tacoma automatic (A761E) and RF1A transfer case:** appears in an early gateway profile skeleton. Superseded by the 6HP28 and ATC700.
- **Toyota ECU kept:** removed in the current plan.

## Possible later change

An 8HP transmission is a possible future step. It would change which donor modules are required, so the module table would need revisiting. Not in scope yet.
