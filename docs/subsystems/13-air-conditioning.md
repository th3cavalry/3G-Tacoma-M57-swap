# 13 Air conditioning

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal (owner decision)

Let the DDE control the A/C compressor. Keep the Tacoma manual A/C controls.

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

## The compressor problem

The 2GR compressor will not bolt to the M57, so the BMW compressor is likely. Unknowns:
- Is the donor E70 35d compressor **clutched**, or a **clutchless variable** unit controlled by the BMW climate module through a control valve? Not confirmed. Check the donor: 2-wire clutch connector at the front, or a valve connector at the back.
- It has no Toyota lock sensor, so the Tacoma amplifier will shut the A/C off unless the lock signal is supplied.
- Does the EDC17CP09 in the E70 have a usable compressor relay output? Not confirmed.

## Concept A: DDE controls the compressor (owner preference, `untested`)

```
Tacoma knobs --> A/C amplifier --CAN (A/C request)--> gateway --> DDE (climate frame, 0x1B5 in repo notes)
DDE --> compressor relay output (if it exists) --> BMW compressor clutch
Gateway --> Tacoma CAN: engine speed for the amplifier
XIAO#3 --> fake lock-sensor pulse to A14-4/A14-33 (synced to engine RPM) so the amplifier stays happy
```

- Supplying the climate frame also clears DDE fault 4BF3 instead of masking it.
- The DDE then knows the A/C load for idle-up and torque.

## Concept B: fallback

- Tacoma amplifier keeps grounding the MG CLT relay (factory path).
- A DDE-controlled relay contact (or a gateway-driven relay) in series acts as a "permit".
- Lock-sensor pulse still needed.

## If the BMW compressor is clutchless

Needs a PWM drive on the control valve. The DDE may have no output for it. Options: an ESP32 PWM driver commanded by the gateway, or use a clutched compressor that fits the M57 bracket. Decide after inspecting the donor.

## Failure modes

Amplifier sees no lock signal: A/C cuts out after a few seconds, A/C light blinks. Lock pulse not following RPM: same. DDE does not get the request: no idle-up, possible stall at idle with A/C load.

## Open questions

- Donor compressor type.
- DDE compressor output and its pin.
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
