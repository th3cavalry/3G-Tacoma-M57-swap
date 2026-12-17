# Subsystems: ground-floor baseline (ALL UNVERIFIED)

> **NO WIRING IN THIS FOLDER HAS BEEN VERIFIED OR TESTED.**
> Every pin, CAN ID, signal level and wiring path is a hypothesis. Each page is a rough baseline that sets out how a subsystem might be laid out, connected and controlled. Each one still needs bench testing before it goes near the truck. The plan is to take the subsystems one at a time and move each from "unverified concept" to "proven, working subsystem".

Status words (same as the [repo README](../../README.md#conventions)): `listed` = stated in a published source, `analogy` = from a different chassis or model, `untested` = our inference, `unconfirmed` = secondary or AI-generated source, or sources disagree. Do not wire from anything marked `unconfirmed`.

Scope note: this build keeps the genuine CAS3 and keys. Nothing in these pages covers immobilizer bypass, CAS/EWS emulation, key cloning or VIN editing.

## Pages

| # | Page | Subsystem |
|---|---|---|
| 01 | [two-bus-architecture](01-two-bus-architecture.md) | BMW PT-CAN trunk, Tacoma CAN, gateway, termination, JBE question |
| 02 | [toyota-abs-to-bmw](02-toyota-abs-to-bmw.md) | Toyota skid control ECU to BMW "DSC", and DDE data back to the Toyota ECU |
| 03 | [wheel-speed](03-wheel-speed.md) | Wheel and vehicle speed for every consumer |
| 04 | [4x4-and-atc700](04-4x4-and-atc700.md) | Tacoma 4WD dial, 4WD ECU, A.D.D. front axle, ATC700 control |
| 05 | [dde](05-dde.md) | DDE7.3 (EDC17CP09) power, wake, inputs |
| 06 | [cas3](06-cas3.md) | CAS3 power, terminal outputs, Tacoma push-button start bridge |
| 07 | [egs-6hp28](07-egs-6hp28.md) | 6HP28 controller (GS19D) power-up and required frames |
| 08 | [tacoma-chassis-integration](08-tacoma-chassis-integration.md) | What the removed ECM did, harness, fuses, grounds, mounting |
| 09 | [brake-pedal](09-brake-pedal.md) | One Toyota stop-lamp switch feeding the BMW side |
| 10 | [shifter-brake-interlock](10-shifter-brake-interlock.md) | Shift-lock logic (works with [../shifter.md](../shifter.md)) |
| 11 | [accelerator-and-fuel](11-accelerator-and-fuel.md) | Pedal and fuel pump, brief baseline |
| 12 | [controller-allocation](12-controller-allocation.md) | Which controller does what, power front-ends, pin budgets |
| 13 | [air-conditioning](13-air-conditioning.md) | DDE-controlled compressor, Tacoma A/C amplifier |
| 14 | [option-no-cas](14-option-no-cas.md) | Option: drop CAS3 + JBE with the DDE/EGS immobiliser removed (not decided) |

## Overall system diagram (`untested`)

```
               TACOMA SIDE (unchanged except ECM removed)                 BMW SIDE (new PT-CAN trunk, 500 kbps)
 +-------------+ +-------------+ +------------+ +--------------+      +-------+ +-------+ +-------+ +-------+
 | Skid control| | Combination | | 4WD control| | A/C amp,     |      | DDE   | | EGS   | | CAS3  | | (EKP) |
 | ECU ABS/VSC | | meter       | | ECU (kept) | | smart key ECU|      | 7.3   | | GS19D | |       | | opt.  |
 +------+------+ +------+------+ +-----+------+ +------+-------+      +---+---+ +---+---+ +---+---+ +---+---+
 =======+===============+==============+===============+== Tacoma CAN  ====+=========+=========+=========+== PT-CAN
        |  (add 120 ohm where the ECM was, only if the ECM was an end node)  |  15WUP -+-- from CAS3 --+
        +---------------- CAN1 (TWAI) +------------------+ CAN2 (MCP2515) --+  120 ohm at both trunk ends
                                      |  ESP32-CAN-X2    |                   +-- XIAO #1 shifter / GWS node
                                      |  GATEWAY         |                   +-- XIAO #2 transfer-case node
                                      +--------+---------+                   +-- (XIAO #4 bench sniffer)
                                               | one-way UART (optional)          +-- JBE (kept; CAS3 on its
                                      +--------+---------+                         private K-CAN, page 01)
                                      | T-Beam Supreme   |  logger / GPS / LoRa telemetry, NOT in control path
                                      +------------------+
 Hard-wired, no ESP32 in the path: Toyota stop-lamp switch -> DDE brake + brake-test inputs; CAS3 KL50 -> starter relay.
 XIAO #3 "Tacoma I/O node": start-button bridge to CAS3, brake monitor, misc discrete I/O.
```

## Controller allocation (summary, details in [12](12-controller-allocation.md))

| Controller | Job |
|---|---|
| ESP32-CAN-X2 | Gateway: Toyota <-> BMW translation, "DSC" frames, Tacoma meter/VSC/A/C frames |
| XIAO #1 | Shifter / GWS emulation ([../shifter.md](../shifter.md)) |
| XIAO #2 | Transfer case: ATC700 motor, Hall, current, 4WD ECU actuator emulation |
| XIAO #3 | Tacoma I/O: start bridge to CAS3, brake monitor, A/C lock-sensor pulse if needed |
| XIAO #4 | Bench sniffer / injector, later spare |
| XIAO #5 | Hot spare, pre-flashed |
| T-Beam Supreme | Logging, GPS speed reference, LoRa telemetry; never in the control path |

## Order of proof (one subsystem at a time)

0. **Capture Tacoma CAN with the 2GR ECM still running** (key on, idle, rev, A/C on and off, every gear, 2H/4H/4L, VSC off, brake, cruise). The Toyota frames the gateway has to fake are not published for the 3rd gen Tacoma. If the ECM is already out, reconnect it temporarily or log another 2016-2023 V6 Tacoma.
1. Bench BMW core: CAS3 + DDE + EGS (+ JBE) on a bench PT-CAN. Prove bitrate, termination, 15WUP, KL15, and which bus carries CAS3 traffic. Then repeat without the JBE.
2. Gateway: sniff, then pass-through, then first synthetic frames.
3. Brake chain (hard-wired to the DDE, monitored by nodes).
4. Engine start and run with DDE masks.
5. EGS + shifter node (P/R/N/D, interlock).
6. "DSC" emulation (0x0CE, 0x1A0, 0x19E) from Toyota wheel speeds.
7. Tacoma meter frames (RPM, coolant, MIL, gear).
8. A/C.
9. 4x4 dial, 4WD ECU, A.D.D., ATC700.
10. VSC/TRAC torque reduction to the DDE (0x0B6).
11. Telemetry and logging.

## Answered by targeted research (2026-12-16, still unverified)

- CAS3 is on K-CAN + CAS-bus, not PT-CAN; it reaches the DDE/EGS through the JBE. **The JBE stays**, on a private K-CAN stub with the CAS3 (pages 01, 06).
- DDE pin analogy (N57 EDC17CP09): X20001 40-pin + 8-pin power, PT-CAN 19/20, no KL30 pin (page 05).
- E70 selector: PT-CAN main path, LIN redundant, no cross-check; likely 0x198 (pages 07, 10).
- A/C: on the E70 the IHKA/JBE drive the compressor control valve and the DDE only vetoes; the 35d compressor is clutched (page 13).
- 3rd gen Tacoma CAN: 4 buses, ECM on Bus 2; community DBC mapped in [../tacoma-can-map.md](../tacoma-can-map.md) (pages 02, 04, 08).
- Tacoma 4WD ECU needs "shift position N" over CAN (likely 0x3BC); 3rd gen TL1/TL2/TL3 table found (page 04).

## Still unknown (bench measurements)

- Exact E70 35d DDE7.3 pins and A_S_Start pin.
- GS19D connector (E9x 16-pin vs E65 two-PT-CAN-pair conflict).
- E70 0x198 and EGS display frame layouts, counters, LIN IDs.
- JBE needs on K-CAN; VGSG/EKPS PT-CAN membership.
- BMW brake switch contact logic; pedal track voltages.
- VGSG/ATC700 connectors, motor current, Hall resolution, resistor value, DSC-to-VGSG frame.
- Tacoma TRAC torque request frame, checksum confirmation, Central Gateway reaction to a missing ECM.
- Whether the Tacoma certification ECU gives STAR with no ECM (do not defeat it).
- Tacoma A/C lock-sensor waveform.
