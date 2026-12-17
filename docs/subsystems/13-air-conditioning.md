# 13 Air conditioning

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal (owner decision)

Let the DDE control the A/C compressor. Keep the Tacoma manual A/C controls. (Adapted after research: on the E70 the DDE only vetoes; see below.)

## How the stock 2016 Tacoma does it

| Claim | Status | Source |
|---|---|---|
| The manual knobs feed the A/C amplifier; the amplifier talks to the ECM over CAN | `listed` / forum | [1][2] |
| The A/C amplifier, not the ECM, switches the compressor: it grounds the MG CLT relay coil on its MGC terminal | `listed` (manual text quoted on forum) | [3] |
| The ECM sends engine speed to the A/C amplifier over CAN | `listed` | [1] |
| The ECM receives the A/C request (idle-up) from the amplifier | forum | [2] |
| The amplifier compares compressor speed (lock sensor) with engine speed; too big a difference = locked compressor, clutch off (B1422) | `listed` | [1] |
| Lock sensor wiring: amplifier A14-4 (LOCK) to compressor A1-2, A14-33 (SG-1) to A1-3 | `listed` | [1] |
| On lock-sensor trucks the amplifier expects a lock signal shortly after commanding the clutch; no signal = clutch off | forum | [4] |
| 3rd gen Tacoma compressor is belt-driven with a magnetic clutch | secondary | [5] |

## How the BMW E70 does it (targeted findings 2026-12-16)

| Claim | Status | Source |
|---|---|---|
| The IHKA (climate module) is the master for the A/C compressor; its command is turned into a variable, proportional drive of the compressor **control valve by the junction box (JBE)** | `listed` | BMW ST605 E70 Climate Control [6] |
| The engine electronics can request a compressor shut-off, via the JBE | `listed` | [6] |
| E70 compressors (N52) have a magnetic clutch plus an external control valve | `listed` | [6] |
| X5 xDrive35d 2009-13 compressor is listed as "A/C compressor with clutch", BMW 64 52 9 185 146 | `listed` (parts catalog) | [7] |
| One forum reply says the E70 may have no clutch; that fits early clutchless N62 units, not the 35d | `unconfirmed` | [8] |
| No A/C compressor output was found on the DDE pinout analogy | `analogy` | [05](05-dde.md) |

**So the DDE does not drive the compressor directly on the E70.** It only asks for a shut-off. The "DDE controls the compressor" plan is adapted below so the DDE still has the final say.

## Baseline: Tacoma controls, DDE has veto (`untested`)

```
Tacoma knobs --> Tacoma A/C amplifier --MGC--> MG CLT relay coil
MG CLT relay contact --> DDE-permit relay contact (series) --> BMW compressor clutch (2-wire)
Gateway: reads the DDE's compressor shut-off / A/C-load frames on PT-CAN --> drives the permit relay
         sends engine speed (likely 0x1C4) to the Tacoma amplifier
         sends the A/C request to the DDE as the climate frame (0x1B5 in repo notes; clears or avoids 4BF3)
XIAO#3:  PWM to the compressor control valve (low-side MOSFET + flyback diode), fixed duty to start
         fake lock-sensor pulse to amplifier A14-4 / A14-33, synced to engine RPM
```

- The DDE gets the A/C load and can veto (shut-off during full load, overheating, start), which is the factory BMW split.
- The valve duty-to-displacement curve was not found. Start with a fixed duty and tune by evaporator temperature (Tacoma 0x354 AC_EVAP_TEMP, `dbc`).
- The Tacoma DBC shows the compressor state on 0x237 (B0 0x01 on / 0x00 off) and AC_ARMED on 0x3B0 ([../tacoma-can-map.md](../tacoma-can-map.md)). Which ECU sends them is not known.
- Alternative: since the JBE stays in the truck ([01](01-two-bus-architecture.md)), it could drive the valve natively if it got IHKA commands on K-CAN. That needs a K-CAN source we don't have, so it is not the baseline.

## Failure modes

Amplifier sees no lock signal: A/C cuts out after a few seconds, A/C light blinks. Lock pulse not following RPM: same. DDE does not get the request: no idle-up, possible stall at idle with A/C load.

## Open questions

- Donor compressor type.
- Which PT-CAN frame carries the DDE compressor shut-off / A/C load, and its layout.
- Valve control frequency and duty range.
- Tacoma A/C request and engine-speed frame IDs (CAN log with the ECM running, A/C on and off).
- Lock-sensor signal shape and pulses per rev (scope it before the 2GR comes out).

## Bench tests

- [ ] Inspect donor compressor connectors.
- [ ] Scope the Tacoma lock sensor at idle and at 2,000 rpm.
- [ ] Log Tacoma CAN with A/C on/off.
- [ ] Feed a fake lock pulse to the amplifier on the bench; confirm it keeps MGC on.

## Sources

1. [ttguide compressor lock sensor circuit B1422](https://www.ttguide.net/compressor-lock-sensor-circuit-b1422-1692.html)
2. [TacomaWorld A/C light blinking troubleshooting](https://www.tacomaworld.com/threads/a-c-light-blinking-troubleshooting-guide.440200/page-11)
3. [TacomaWorld MG CLT relay post](https://www.tacomaworld.com/posts/30766338)
4. [TacomaWorld lock sensor post](https://www.tacomaworld.com/posts/29742349)
5. [go-parts Tacoma A/C compressor overview](https://www.go-parts.com/garage/a-c-compressor-toyota-tacoma-2016-2025)
6. [BMW ST605 E70 Climate Control Systems](https://ia800902.us.archive.org/26/items/BMWTechnicalTrainingDocuments/ST605%20E70%20Complete%20Vehicle/08_E70%20Climate%20Control%20Systems.pdf)
7. [Pelican Parts E70 A/C compressors](https://www.pelicanparts.com/cat/r_be70/ventac_a-c-compressors-and-parts)
8. [Bimmerfest E70 A/C clutch relay thread](https://www.bimmerfest.com/threads/ac-clutch-relay-location.1479739/)
