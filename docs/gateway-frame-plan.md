# Gateway frame plan (translate vs emulate)

> **Research plan only. Nothing here is verified.** IDs come from public reverse-engineering work, DBCs and repair-manual signal tables. BMW layouts are mostly from E65/E9x petrol cars, not the E70 DDE7.3. Scalings and bit positions are leads for the logger, not specifications. Test criteria: [testing](testing/README.md).

Status words: `listed`, `dbc`, `analogy`, `unconfirmed` (see [README](../README.md#conventions)). Researched 2026-12-16.

Classes: **N** native (a kept module sends it), **T** translate (data exists on the other bus), **E** emulate (no source, synthesize), **M** mask in the DDE calibration instead.
Priority: **P1** start / drivability / safety, **P2** clears warnings and DTCs, **P3** nice to have.

## Summary

- **BMW side is mostly emulation.** The EGS and DDE expect a CAS, DSC, KOMBI and GWS that are gone. Only the wheel/vehicle speed and brake/TRAC groups can be translated from the Toyota skid control ECU.
- **Toyota side is mostly translation.** Every ECM signal the kept Toyota modules use (RPM, coolant, pedal/torque, shift position, MIL, fuel used) has a source in DDE or EGS frames. The ECM/TCU alive and network-management frames, config frames, and one hard wire (the certification ECU's NE engine-speed input) must be emulated.
- **Frame rate matters.** An E65 6HP26 relay project moved with only four frames (0x0AA, 0x130, 0x192, 0x1D0) but showed a transmission fault; with the full set it still faulted until the relay ran at 200 Hz instead of 10 Hz (`analogy`) [1][2]. Send every frame at its native rate.

## BMW side (PT-CAN 500 kbps)

### What the EGS (GS19D) needs

A Bosch 6HP26 document summarised in the E65 reverse-engineering repo lists the EGS inputs: selector, 0x130 terminal status, 0x2FC central locking, 0x1D0 engine data, 0x0CE wheel speeds, a braking request (EMF) and 0x3B4 operating voltage; outputs are 0x0B5 torque request plus transmission data and display frames (`listed`) [3]. E70/E9x GS19D fault texts name the same dependencies: CF34 (DSC), CF35 / CF37 (CAS), CF2B / CF30 (GWS), CF2F (LIN from GWS), CF33 (DME-DDE), CF07 (PT-CAN) (`listed`).

| Frame | Original sender | Class | Notes | Prio | Conf. |
|---|---|---|---|---|---|
| 0x0A8, 0x0A9, 0x0AA torque / RPM / pedal | DDE | N | 10 ms; checksum byte 0, counter bits 8-11 (E9x) | P1 | dbc |
| 0x1D0 engine data | DDE | N | 100 ms; coolant -48 offset, engine state, shift-lock request | P1 | listed / dbc |
| 0x3B4 operating voltage | Power module (E65) / DDE (E9x) | N if DDE7.3 sends it, else E | 12-bit x 0.015 V (three sources) vs 24-bit x 0.001 V (one) | P1 | listed / conflict |
| 0x0CE wheel speeds | DSC | **T** from Toyota 0x0AA | scaling conflict 0.0625 vs 0.0644 km/h/bit | P1 | dbc |
| 0x1A0 vehicle speed | DSC | **T** from Toyota 0x0B4 + 0x0AA | 20 ms; counter + checksum; 0.1 vs 0.103 factor conflict | P1 | dbc |
| 0x19E DSC status | DSC | **T/E** (brake from Toyota 0x226/0x220, rest fixed) | counter + checksum | P1 | dbc |
| 0x0B6 DSC torque request | DSC | **E** "no request", optional **T** from Toyota TRAC | 20 ms; checksum + counter | P2 (safety decision) | dbc |
| 0x130 terminal status | CAS | **E** from Tacoma IG / start state | 100 ms; 4-bit counter + 4-bit checksum | P1 | dbc |
| 0x2FC central locking | CAS | **E** static | layout unknown | P2 | listed / unconfirmed |
| 0x198 GWS selector (+ LIN) | GWS | **E** by XIAO #1 | complement nibbles, counter, DLC 5 (E9x); LIN path may only leave a stored fault (DKG analogy) | P1 | dbc |
| 0x1B4, 0x330, 0x310, 0x2F8 KOMBI | KOMBI | **E** (mileage could be **T**) | unknown | P2 | analogy |
| 0x0B5, 0x0BA, 0x1A2, 0x1D2, 0x304 | EGS | N (outputs) | DDE must receive 0x0B5 for shift torque intervention | P1 | analogy |

### DDE7.3

| Frame | Class | Notes | Conf. |
|---|---|---|---|
| 0x130 | E | also needed by the EGS | dbc |
| 0x0CE / 0x1A0 | T | 3F62 already matched; do not mask | listed |
| 0x19E, 0x0B6, 0x0C4 | E or M | petrol analogues CDA5 / CD98 / CDA1; 0x0C4 could be T from Toyota steering angle | analogy |
| 0x335 EKP | N or M | 49B8 | listed |
| 0x1B4 KOMBI | E or M | 4992 | listed |
| 0x194 cruise stalk | M (or E from the Toyota stalk) | 4C03 | listed |
| 0x1B5 A/C | T from Toyota 0x237 / 0x3B0, or M | 4BF3 | listed / dbc |
| 0x330 / 0x310 / 0x2F8 | E | possibly service / regeneration timers | analogy |
| 0x380 VIN, 0x388 vehicle type | E or M | | analogy |

### EKP (if kept)

Receives 0x0AA (native), sends 0x335. May watch 0x130 and the 0x135 crash shut-off from the ACSM (`unconfirmed`). Safety: with the ACSM gone nothing commands a crash fuel cut. Consider forwarding the Toyota airbag collision signal (the Toyota ECM used it for fuel cut) to 0x135 or a DDE input (P2, `unconfirmed`).

### GWS emulator (XIAO #1)

- TX 0x198 (E9x DBC): 4-bit counter bits 0-3, lever position bits 12-15 with a complement nibble in 16-19, Park button bits 24-25 with a redundant copy, DLC 5, no checksum (`dbc`) [4].
- RX: E9x EGS display is 0x1D2 (lever + XOR nibble, gear, counter). 0x3FD is F-series; no evidence it is used on the E70 (`dbc` / `analogy`).
- Also read 0x1D0 shift-lock request and brake state.

### Transfer-case controller (XIAO #2)

The original VGSG complains about missing 0x0CE, 0x0BB (DSC torque setpoint), 0x0C4, 0x1A0, 0x1D0. The ESP32 is the torque-split master here, so it reads 0x0A8 / 0x0AA / 0x0BA / 0x1D0 on PT-CAN and Toyota 0x0AA / 0x0B4 / steering 0x025 / 0x226 / 0x220 / 0x39E directly. 0x0BB is not needed.

## Toyota side (500 kbps, ECM slot on Central Gateway Bus 2)

The Tacoma ECM contains the transmission controller too, so every "TCU" frame must also come from the gateway (`listed`) [5]. Inject on the ECM's Bus 2 branch; whether the Central Gateway forwards injected frames to the other buses is `unconfirmed`.

### What each kept module takes from the ECM (`listed`, ttguide Tacoma 2015-2018)

| Module | Uses from ECM | Without ECM | Gateway |
|---|---|---|---|
| Skid control ECU | shift position, throttle, engine speed, intake air temp, engine torque request, accelerator, TC terminal (hydraulic version adds ambient, coolant, vehicle info) [6][7] | VSC + TRC off, lamp on, U0100; ABS not listed as affected [8] | T RPM, pedal, torque, shift; E throttle / IAT / info |
| Combination meter | RPM, coolant, starter, P/R/N/D, gear, mode, ATF temp range, MIL, cruise, charge light, engine type info, fuel used, speed tolerance | tach 0, coolant warning on, shift indicators off, cruise indicator blinks [8] | T RPM, coolant, gear, MIL, fuel, ATF temp, starter; E config IDs, speed tolerance, charge lamp |
| 4WD control ECU | shift position N, neutral switch error flag [9] | H4 <-> L4 prohibited [10] | T N from EGS / lever |
| A/C amplifier | engine speed (CAN), for compressor lock check [11] | expect B1422 and clutch cut (inference) | T RPM |
| Certification ECU | engine speed on CAN **and** a hard-wired NE pulse (ECM NEO to C27-14 NE); starter-off permission; engine-start / "EFI code" exchange [12][13] | B2286 / P0335 if NE and CAN disagree; with both missing, cranking stops after 6 s (press) or runs up to 30 s (press and hold) [12] | T RPM on CAN **and** generate an NE pulse on the wire. Immobiliser exchange: see note below |
| Main body ECU | DRL, alarm, shift-linked auto lock | those functions off, U0100 [8] | T shift; E NM |
| Airbag | sends collision signal to the ECM for fuel cut | fuel cut not performed [8] | forward to BMW side (P2) |

**Start-path warning:** the certification ECU data list shows it waits on an "EFI code receive" exchange with the ECM. Without an ECM, the Toyota start request (STAR) may be blocked or degraded (`unconfirmed`). This repo does not research defeating it. If it blocks, the fallback in [subsystems/06](subsystems/06-power-and-start.md) applies: the Toyota smart key handles power modes only and XIAO #3 runs the start path. Test A-6 settles it.

### Frame list (community Tacoma DBC, senders inferred; see [tacoma-can-map](tacoma-can-map.md))

| Toyota ID | Content | Class | BMW source | Scaling | Prio |
|---|---|---|---|---|---|
| 0x1C4 ENGINE_RPM | RPM x0.78125 | T | 0x0AA | known (dbc) | P1 |
| NE hard wire | engine-speed pulse to certification ECU | T (GPIO pulse) | 0x0AA | pulses/rev unknown | P1 |
| 0x2C1 GAS_PEDAL | torques x0.03125 Nm, pedal | T | 0x0AA, 0x0A8 | partial | P1 (VSC/TRC) |
| 0x3BC GEAR_PACKET | P/R/N/D/S, sport gear | T | 0x198 (XIAO #1) or 0x1D2 / 0x0BA | enum | P1 |
| 0x1D0 ECT1F03 (Toyota) | turbine speed, gear, lockup | T | 0x0BA, 0x1A2 | partial | P2 |
| 0x3BB ENG1S92 | coolant, starter flags | T | 0x1D0 | partial | P1 |
| 0x3D3 ENG1S28 | fuel used | T | 0x1D0 injection quantity | partial | P3 |
| MIL request | ID unknown | T | DDE fault state | unknown | P2 |
| 0x1D2 / 0x1D3 PCM_CRUISE | cruise state | E (off) | - | known | P2 |
| 0x2C7, 0x4C1, 0x4C3 | ECM / TCU alive, network management | **E (must)** | - | replay | P1 |
| 0x498-0x4AF | engine / transmission type and config | E (replay) | - | replay | P2 |
| 0x1EA | load indicator | E | - | unknown | P3 |

Toyota checksum (assumed): last byte = (ID high + ID low + DLC + data bytes) AND 0xFF. Confirm per frame (test A-2).

Name clash: Toyota 0x1D0 / 0x1D2 and BMW 0x1D0 / 0x1D2 mean different things. Use prefixed names in code (`TOY_0x1D0`, `BMW_0x1D0`).

## Open items and the tests that settle them

| Unknown | Test |
|---|---|
| Which Toyota IDs come from the ECM | [A-3](testing/A-tacoma-in-vehicle.md#a-3-ecm-unplugged-frame-and-dtc-inventory) |
| Which of those each module needs | [D-4](testing/D-gateway-and-nodes.md#d-4-toyota-ecm-stand-in-in-the-running-truck-ecm-unplugged-parked) |
| Toyota checksum per frame | [A-2](testing/A-tacoma-in-vehicle.md#a-2-checksum-and-rate-check-on-captured-frames) |
| NE pulses per revolution | [A-5](testing/A-tacoma-in-vehicle.md#a-5-ne-engine-speed-wire-to-the-certification-ecu) |
| Certification ECU behaviour without ECM | [A-6](testing/A-tacoma-in-vehicle.md#a-6-smart-key-power-modes-and-star-with-the-ecm-unplugged) |
| DDE7.3 PT-CAN frames, rates, checksums | [C-4](testing/C-bmw-bench.md#c-4-pt-can-frame-inventory) |
| Minimal EGS frame set on this GS19D | [C-7](testing/C-bmw-bench.md#c-7-egs-required-frames-matrix) |
| GWS LIN requirement | [C-8](testing/C-bmw-bench.md#c-8-gws-emulator-acceptance) |
| Toyota MIL / odometer / airbag frame IDs | [A-4](testing/A-tacoma-in-vehicle.md#a-4-targeted-event-captures) |

Note: the donor E70 has no power and is being stripped, so a running-car PT-CAN log is not possible. BMW rates and layouts come from bench-powered modules (section C) plus published logs.

## Sources

1. [rusefi forum: E65 6HP26 relay](https://rusefi.com/forum/viewtopic.php?f=2&t=2241)
2. [bimmerforums: 6hp26 CAN bus gateway project](https://www.bimmerforums.com/forum/showthread.php?2460902-6hp26-CAN-bus-gateway-project=&p=30779013)
3. [HeinrichG-V12/E65_ReverseEngineering](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/README.md)
4. [opendbc BMW E8x/E9x DBC (dzid26)](https://github.com/dzid26/opendbc-BMW-E8x-E9x/blob/master/opendbc/dbc/bmw_e9x_e8x.dbc)
5. [ttguide engine immobiliser (ECM contains the TCU)](https://www.ttguide.net/engine-immobiliser-1838.html)
6. [ttguide skid control system diagram (vacuum)](https://www.ttguide.net/system-diagram-617.html)
7. [ttguide skid control system diagram (hydraulic)](https://www.ttguide.net/system-diagram-536.html)
8. [ttguide CAN fail-safe chart](https://www.ttguide.net/fail-safe-chart-1510.html)
9. [ttguide 4WD system diagram](https://www.ttguide.net/system-diagram-1466.html)
10. [ttguide 4WD fail-safe chart](https://www.ttguide.net/fail-safe-chart-1472.html)
11. [ttguide compressor lock sensor B1422](https://www.ttguide.net/compressor_lock_sensor_circuit_b1422_-1692.html)
12. [ttguide B2286 / P0335 runnable signal](https://www.ttguide.net/runnable-signal-malfunction-b2286-p0335-906.html)
13. [ttguide certification ECU data list](https://www.ttguide.net/data_list_active_test-1851.html)

Other references: [nberlette E90 DBC](https://github.com/nberlette/canbus/blob/main/dbc/bmw-e90.dbc), [E65 0x1D0](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/docs/0x1D0.md), [E65 0x1A0](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/docs/0x1A0.md), [E65 0x3B4](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/docs/0x3B4.md), [E65 0x0B6](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/docs/0x0B6.md), [opendbc Toyota nodsu](https://github.com/BogGyver/opendbc/blob/tesla_unity_dev/toyota_nodsu_pt_generated.dbc), [Home Assistant Toyota CAN decode](https://community.home-assistant.io/t/project-decoding-my-toyotas-can-bus-from-scratch-to-rebuild-the-factory-app-read-only-in-ha/1020667), [Stm32-vcu BMW E65](https://github.com/damienmaguire/Stm32-vcu/blob/master/src/BMW_E65.cpp).
