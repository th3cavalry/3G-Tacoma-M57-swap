# Overseas M57 swap notes (UK, Australia, Europe)

> **Nothing here is verified on this build.** Almost every overseas source covers DDE4/5/6 (EDC15/16), usually with an immobiliser delete, in Land Rover, Patrol, Land Cruiser or Ranger chassis. Treat DDE7.3 / GS19D / Toyota implications as `analogy` until bench tested.

Status words as in the [README](../README.md#conventions). Researched 2026-12-16.

## What carries over directly

| Finding | Status | Source |
|---|---|---|
| The DDE switches its own main relay and has an after-run; House of Torque gives roughly 15-30 s before the relay drops out. Do not cut DDE KL30 while it is awake | `listed` (DDE4-6) | [House of Torque wiring guide](https://house-of-torque.com/eninge_conversion_wiring/) |
| Main-relay feed 6.0 mm2, ECU supply wires 2.5 mm2 (BMW practice) | `listed` | same |
| Put a race kill switch on KL15 and the starter path, not on the DDE KL30 | `untested` (follows from the above) | |
| CAN termination rule, power off: 60 ohm leave; 120 ohm add one 120 ohm; open circuit add two | `listed` | [House of Torque wiring](https://house-of-torque.com/wiring/) |
| BMW brake switches: brake light switch NC (closed to ground, pedal released); brake light test switch NO (closed to +12 V, pedal pressed). BMW switch pins 1 = 12 V, 2 = ground, 3 = test, 4 = brake light. A "brake switch converter" makes both from one 12 V input | `listed` (DDE5) | [House of Torque DDE5 harness v11](https://house-of-torque.com/wp-content/uploads/2025/03/Installation-Instructions-Harness-DDE5-WA-v11.pdf) |
| DDE6-era fuel pumps run through the CAN pump module; builders usually feed the pump from an ignition relay instead | `listed` (DDE6) | same |
| E70 6HP28X loom: only KL30 (10 A), KL15 (5 A), ground and CAN to the DDE; electronic shifter on CAN; no CAS/JBE mentioned. Will not work with mechanical-shifter models | `listed` | [House of Torque 6HP loom](https://house-of-torque.com/wp-content/uploads/2024/04/6hp-Loom-Instructions-V1.pdf) |
| BMW ZF boxes have no reverse-lamp output; builders trigger reverse lamps from CAN | `listed` | [Fusion Fab CANBUS module](https://www.fusionfabindustries.com.au/products/canbus-module) |
| A 6HP26 CAN gateway threw a transmission fault at a 10 Hz queue rate, fixed at 200 Hz | `listed` (E65) | [bimmerforums 6hp26 CAN gateway](https://www.bimmerforums.com/forum/showthread.php?2460902-6hp26-CAN-bus-gateway-project=&p=30779013) |
| Oil lamp: wire directly to the oil pressure switch (DDE output varies). DDE5/6 have no charge-lamp output; fit a voltmeter | `listed` | House of Torque, [MW Machines](https://mwmachines.co.uk/shop/m57-stand-alone-manual-body-harness) |
| Builders let the host switch the A/C clutch and use the controller only for permission | `listed` (DDE6) | [House of Torque DDE6 auto to TDCi](https://house-of-torque.com/wp-content/uploads/2022/07/DDE6-Auto-to-TDCI-2.4.pdf) |
| Overseas builders discard the BMW transfer case and adapt the 6HP "X" to the host transfer case | `listed` | [House of Torque transmission](https://house-of-torque.com/transmission/) |

## Frames a 6HP26 gateway relayed (E65, `analogy`)

0x0A8, 0x0A9, 0x0AA (torque/RPM), 0x0CE, 0x19E, 0x1A0 (DSC), 0x130 (terminal status), 0x192 (E65 selector), 0x1D0 (engine data), 0x2FC (locking), 0x308 (MSA), 0x332. Source: [rusefi forum](https://rusefi.com/forum/viewtopic.php?t=1845&start=120). Sniff the real bus before emulating anything.

## Projects and products worth watching

| Name | What | Note |
|---|---|---|
| [jhisaksen-png/m57-smart-display-gauge](https://github.com/jhisaksen-png/m57-smart-display-gauge) | Listen-only PT-CAN reader: 0x0AA, 0x0A8, 0x0BA gear/trans temp, 0x1A2 lockup, 0x1D0 coolant/boost | Good first validation tool |
| [LiTrek CAN converter](https://litrek.com.au/converter/) | 4-channel CAN converter, E70 M57N2 into Defender | In development; DDE5/6 only planned |
| Fusion Fab / CAN Solutions | M57 CANBUS module for Patrol/Land Cruiser | Tacho, lamps, fan, reverse, A/C via CAN |
| Kingpin, House of Torque Puma controller | Land Rover dash translators | Design reference only |
| [projectgus bmw_gear_selector](https://github.com/projectgus/car_hacking/tree/main/bmw_gear_selector), [grzezzz/BMWShifter](https://github.com/grzezzz/BMWShifter) | BMW electronic shifter drivers | Newer/different protocol |

No published build removes a **Toyota** ECM and keeps ABS/VSC/cruise working. The Tacoma gateway is new ground.

## Where this disagrees with our repo

- The research found opendbc has no 0x3BB and no torque in 0x2C1. The Tacoma-specific DBC in [tacoma-can-map](tacoma-can-map.md) does define both, so this is resolved for now, still pending our own capture.
- Fekzen's EDC17 tables show the DDE taking KL15 directly from the CAS, and an N47 table lists a direct DDE-to-CAS bus line. Our repo assumes CAS-to-DDE goes only through the JBE. Check the E70 wiring diagram. See also [subsystems/14](subsystems/14-option-no-cas.md).
- Keeping a real E70 GWS on the bus (House of Torque) is a proven alternative to emulating it.

## Toyota analogy (Prado / Land Cruiser 100 manuals)

C1201: if a trouble signal from the engine control system lasts 5 s with the engine at 500 rpm or more, the skid ECU prohibits TRC and VSC ([RM990E](https://toyotamanuals.gitlab.io/PZ471-Z00W0-CA/htmlweb/rm/rm990e/m_05_0774.pdf)). The gateway must send a valid, continuous RPM frame and whatever "no engine fault" status the ECM sends. Capture it before the ECM comes out.
