# 02 Toyota ABS/VSC to BMW, and back

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

- The DDE and EGS see a "DSC" built from the Toyota skid control ECU's data.
- The Toyota skid control ECU sees an "ECM" built from DDE data, so VSC/TRAC keep working and can cut engine torque.

## What the Tacoma skid control ECU exchanges (`listed`, 2015-2018 Tacoma manual)

- **ECM to skid control:** shift position, throttle position, engine speed, intake air temperature, engine torque request, accelerator pedal position, diagnosis signal (vacuum-booster version) [1]. Hydraulic-booster version: throttle, engine speed, accelerator pedal, intake/ambient temperature, coolant temperature, vehicle information [2].
- **Skid control to ECM:** wheel speed and VSC data. The hydraulic version adds a "throttle opening angle request", which is the TRAC/VSC torque-reduction request [1][2].
- The skid ECU's data list includes "Real Engine Torque", "TRC Engine Ctrl Status", "EFI Communication Open" and "EFI Communication Invalid" [3], so it detects a missing or invalid ECM.
- With the ECM lost, the meter treats ECM signals as 0, lights the coolant temperature warning, and U0100 is logged [4].

## Update 2026-12-16: 3rd gen Tacoma DBC

A community DBC for the 3rd gen Tacoma now exists. The full frame map, including what the gateway must send in place of the ECM (0x1C4 RPM, 0x2C1 torque/pedal, 0x3BC gear, 0x3BB coolant, network-management frames) and what it reads (0x0AA, 0x0B4, 0x226, 0x220 TRCACT), is in [../tacoma-can-map.md](../tacoma-can-map.md). The opendbc IDs below match it for wheel speeds, speed and RPM. The TRAC torque-reduction request value is still not decoded.

One forum case (3rd gen Tacoma with a Chevy 350 and the engine harness removed) reported the ABS falling back to basic hydraulic braking, explained as missing ECM throttle/rpm/torque data [9]. No commercial 3rd gen Tacoma ECM CAN emulator was found.

## Toyota frames (`analogy`: opendbc, other Toyotas)

| ID | Name | Content | Source |
|---|---|---|---|
| 0x0AA | WHEEL_SPEEDS | 4 x 16-bit, 0.01 km/h, offset -67.67 | opendbc TNGA / Prius [5] |
| 0x0B4 | SPEED | 16-bit 0.01 km/h + checksum | opendbc [5] |
| 0x0A6 | BRAKE | brake pedal byte | opendbc nodsu [6] |
| 0x1C4 | ENGINE_RPM | 0.78125 rpm/bit (TNGA-K) | opendbc [5] |

Toyota checksum convention in opendbc: sum of ID bytes + length + data, AND 0xFF (`analogy`). The gateway already has a Toyota checksum option to try first.

## BMW DSC frames the DDE/EGS expect (`analogy`, E9x/E65)

| ID | Meaning | Notes |
|---|---|---|
| 0x0CE | 4 wheel speeds | Scaling `unconfirmed`: 0.0643699 km/h/bit (E90 DBC gist) vs 0.0636 (cluster bench jig), about 1% apart. Set by logging at a known speed |
| 0x1A0 | Vehicle speed, 0.1 km/h/count, alive nibble, checksum | E65 RE repo, cluster jig [7] |
| 0x19E | DSC status | E90 notes |
| 0x0B6 | DSC torque request (torque cut) | E90 tool32 list |
| 0x0C4 | Steering angle (DSC) | |

Faults when missing (MSD80 analogy, e90post logs): CD98 (0x0B6), CD9C (0x1A0), CDA5 (0x19E), CDA1 (0x0C4). EGS GS19D: "CF34 message from the DSC" [8]. Codes 49F2 (DDE) and 55C6 (VTG) for missing 0x0CE came from an AI answer and are `unconfirmed`.

## Hardware

None beyond the gateway (see [01](01-two-bus-architecture.md)).

## Gateway logic sketch (`untested`)

```
on Tacoma wheel-speed frame: ws[i] (km/h); cache with timestamp
every 20 ms (BMW rate TBD from a donor log):
  0x0CE <- ws[] / scale_0CE
  0x1A0 <- vehicle speed, counter++, checksum
  0x19E <- static "DSC OK, no intervention" template from donor log
  if Toyota TRAC/VSC torque request active: 0x0B6 <- mapped torque limit
every 10-20 ms toward Tacoma:
  engine speed, throttle/accel, torque frames <- BMW 0x0AA / 0x0A8
  shift position <- EGS gear data
stale rule: Toyota wheel data older than 100 ms -> STOP sending 0x0CE/0x1A0.
            Never repeat the last value (a frozen speed while moving is dangerous).
```

## Failure modes

Frozen wheel speed while moving (EGS picks wrong gear): stale data must lead to silence, not repetition. Bad Toyota torque/throttle frame makes VSC disable itself (acceptable). Wrong sign or scale on 0x0B6 gives unintended torque cut.

## Open questions

- Every Tacoma ECM-to-skid frame ID and layout, and whether they carry counters/checksums.
- Donor E70 DSC frame rates and 0x19E content.
- Can the DDE simply mask DSC faults? The EGS still needs DSC data (CF34), so emulation stays.

## Bench tests

- [ ] Replay a Tacoma log into the gateway; compare synthesized 0x0CE/0x1A0 with a donor log at the same speeds.
- [ ] EGS on the bench with synthetic DSC frames; confirm no CF34.
- [ ] On the truck: VSC lamp off, no U0100 or "EFI Communication" codes.

## Sources

1. [ttguide skid control system diagram (vacuum booster)](https://www.ttguide.net/system-diagram-617.html)
2. [ttguide skid control system diagram (hydraulic booster)](https://www.ttguide.net/system-diagram-536.html)
3. [ttguide skid control data list](https://www.ttguide.net/data_list_active_test-546.html)
4. [ttguide CAN fail-safe chart](https://www.ttguide.net/fail-safe-chart-1510.html)
5. [opendbc Toyota TNGA-K DBC (fork)](https://github.com/BYDcar/opendbc-byd/blob/master/toyota_tnga_k_pt_generated.dbc)
6. [opendbc Toyota nodsu DBC (fork)](https://github.com/BogGyver/opendbc/blob/tesla_unity_dev/toyota_nodsu_pt_generated.dbc)
7. [Cluster bench jig repo](https://github.com/drenchew/Cluster)
8. [e90post GS19D fault log](https://www.e90post.com/forums/showthread.php?p=27915228)
9. [TacomaWorld Gen 3 Tacoma Chevy 350 swap](https://www.tacomaworld.com/threads/gen-3-tacoma-chevy-350-swap.861496/)
