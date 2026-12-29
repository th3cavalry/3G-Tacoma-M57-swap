# Tacoma CAN map (from the CAN_Decoding DBC)

> **Nothing here is verified on this truck.** The frames come from a community DBC captured on a different 2016 Tacoma (TRD Off Road). Who sends each frame is **our inference from the message names**, not from the DBC. Confirm by logging with the ECM plugged in, then unplugged.

Source: [th3cavalry/CAN_Decoding](https://github.com/th3cavalry/CAN_Decoding) (fork of dhaughs/CAN_Decoding, MIT), file `vehicles/toyota/tacoma/3rd_gen_2016_2023/tacoma_3rdgen_hs_can.dbc`. Bus: HS-CAN "DW CAN 01", 500 kbps. 131 messages; the DBC labels most signals "confirmed" against its own captures. It has no sender nodes and no cycle times.

Status words: `dbc` = taken from this DBC; `untested` = our inference.

## Background (`listed`)

- The 3rd gen Tacoma has 4 CAN buses joined by a Central Gateway ECU. The ECM, certification (smart key) ECU, main body ECU and 4WD ECU are on Bus 2 ([ttguide CAN system diagram](https://www.ttguide.net/system_diagram-1502.html)). The gateway's Toyota port goes on Bus 2 at the ECM branch.
- The DBC was logged through the OBD port. Whether every frame below is also on Bus 2 is open.

## Checksum

- 0x220 note in the DBC: checksum = byte 0 + 0x26. That matches the usual Toyota sum (0x02 + 0x20 for the ID, + 4 for the length, + data bytes, AND 0xFF) when the other bytes are zero. So the standard Toyota checksum very likely applies to this truck (`untested`, strong hint).
- 0x237 notes its byte 5 checksum matched neither XOR nor SUM. Still open.

## Frames the gateway probably has to SEND (ECM is gone)

Sender inferred from names (PCM/ENG/ECT = engine/transmission ECM). Verify each by unplugging the ECM and seeing which frames vanish.

| ID | Name | Signals (scale) | Who needs it | Source for our value |
|---|---|---|---|---|
| 0x1C4 | ENGINE_RPM | RPM 16-bit signed x0.78125 rpm; ENGINE_RUNNING bit 27; THA1 intake temp x2.5-40 C | meter tach, skid ECU, A/C amp, smart key 500 rpm cut-off | DDE 0x0AA |
| 0x2C1 | GAS_PEDAL | ETQLVSC, ETQREAL torque x0.03125 Nm; ETQISC; GAS_PEDAL x0.5 %; GAS_RELEASED; checksum byte 7 | skid ECU (torque, pedal), camera | DDE 0x0AA / 0x0A8 |
| 0x3BC | GEAR_PACKET | GEAR (0 D, 1 S, 8 N, 16 R, 32 P); SPORT_GEAR S1-S6; DRIVE_ENGAGED; ATF temp x0.625-50 C | meter gear display, **4WD ECU "shift position N"**, camera | EGS gear frames / shifter node |
| 0x1D0 | ECT1F03 | turbine speed x0.3179 rpm; SFTOUT gear; LUKG lockup; rolling checksum byte 7 | unknown consumers | EGS data (or static) |
| 0x3BB | ENG1S92 | B_TMP coolant x0.5 C; B_ST starter engaged; B_STPE starter pending; other warning flags | meter coolant gauge | DDE 0x1D0 |
| 0x3D3 | ENG1S28 | B_FC fuel per cycle (mL) | meter MID fuel economy | DDE fuel data or estimate |
| 0x1D2 | PCM_CRUISE | cruise state, GAS_RELEASED, checksum | meter, skid ECU | static "cruise off" |
| 0x1EA | ENGINE_LOAD_IND | 16-bit load, scale unknown | unknown | static or estimate |
| 0x2C7, 0x4C1, 0x4C3 | PCM_HEARTBEAT, NM_PCM_ALIVE, NM_TCU_ALIVE | network-management alive frames | Central Gateway / other ECUs (missing = U-codes) | replay captured pattern |
| 0x498-0x4AF | ENG1D5x, ECT1D5x, PCM_DIAG_4xx | mostly raw bytes | unknown | replay or drop, test |
| 0x3A0, 0x3F9, 0x399 | IDLE_ACTUATOR, VARENG, PCM_CRUISE_SM | raw | unknown | replay or drop, test |

## Frames the gateway READS (Toyota modules keep sending them)

| ID | Name | Signals | Used for |
|---|---|---|---|
| 0x0AA | WHEEL_SPEEDS | FR/FL/RR/RL 16-bit x0.01 km/h, offset -67.67 | BMW 0x0CE / 0x1A0 |
| 0x0B4 | SPEED | vehicle speed 16-bit x0.01 km/h; checksum | BMW 0x1A0 cross-check |
| 0x232 | VSC1S14 | wheel pulse counters per wheel, 3-bit counter, checksum | optional speed check |
| 0x226 | BRAKE_MODULE | brake pressure; BRAKE_PRESSED (bit 37); VSCACT; ABSACT | brake state backup, VSC activity |
| 0x220 | VSC2F07 | BRK1/BRK2 brake circuit flags; TRCACT; ABSSLP; checksum | TRAC active flag (torque-cut trigger, still to confirm with TC active) |
| 0x3B7 | ESP_CONTROL | TC/VSC disabled states | logging |
| 0x024 | KINEMATICS | yaw, lateral, longitudinal accel | transfer-case logic (optional) |
| 0x361 | CLUTCH | accel, pedal echo (from VSC) | logging |
| 0x39E | FOUR_WD_STATE | 0x00 2H, 0x08 4H, 0x09 4Lo, 0x10 / 0x0A shifting | transfer-case node mode |
| 0x237 | AC_COMPRESSOR | B0 0x01 on / 0x00 off | A/C (sender unknown: ECM or A/C amp) |
| 0x3B0 | AIR_CONDITIONER_2 | AC_ARMED | A/C request candidate |
| 0x354 | AC_EVAP_TEMP | evap temp x0.5 C | A/C logging |

## Not in the DBC (still to capture)

- VSC/TRAC torque-reduction request value (only a TRCACT flag is decoded). Log with traction control working.
- The A/C request from the amplifier to the ECM, and engine speed to the amplifier (may be 0x1C4).
- Any immobiliser/certification traffic. Not needed; this build leaves the Toyota smart key logic alone.
- 0x1D3 PCM_CRUISE_2 (listed but not seen in its captures).
- Cycle times for every frame.

## Spreadsheet cross-check (2026-12-29)

Compared with the two spreadsheets in the same CAN_Decoding folder (`dbc`, `untested`).

- `..._hs_can_signals.xlsx` marks signals on 0x1D3 and 0x260 "confirmed", but its own message notes say neither frame appeared in any capture. Treat both as unconfirmed.
- It marks VSCACT (0x226 bit 36) "unverified".
- TRCACT and ABSSLP (0x220) are marked "confirmed", but the DBC note says they stayed 0 in normal driving and still need a traction event to confirm.
- `..._service_pids.xlsx` holds ScanGauge request/response PIDs, not broadcast frames, so it adds nothing to the gateway's frame list. Its ECM and transmission PIDs should stop answering once those are removed (`untested`). The TPMS entries may keep working.
- Its "Signed" column does not match the DBC: the DBC defines nearly all signals as unsigned. Take signedness, and anything you generate code from, from the DBC.
- The 0x4AD note (DBC and spreadsheet) calls the engine a 1GR-FE. A 3rd gen Tacoma V6 is the 2GR-FKS, so treat that message's description with caution.

## Extra captures for traction control and ABS

Add to [Phase A test A-1](testing/A-tacoma-in-vehicle.md), in a safe open area:

- [ ] Hard launch on loose dirt with TRAC on, to catch the torque cut.
- [ ] A stop that triggers ABS.
- [ ] The same launch with TRAC off, for comparison.
- [ ] Keep the raw logs, not just decoded values.

## Bench tests

- [ ] Log the stock truck with the ECM in; confirm each ID and scale against this DBC.
- [ ] Unplug the ECM; list which frames disappear (those are the gateway's job) and which DTCs appear.
- [ ] Check the Toyota checksum on 0x0B4, 0x2C1, 0x1D2 against captured frames.
- [ ] Measure cycle times.
