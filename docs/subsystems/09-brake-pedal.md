# 09 Brake pedal

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal

One Toyota stop-lamp switch feeds everything on the BMW side that needs brake state, without disturbing the Toyota stop lamps or skid ECU.

This truck has a **vacuum booster** (owner, 2026-12-30), so the hydraulic-booster skid ECU rows below do not apply. It needs vacuum from the M57's pump.

## Findings

| Claim | Status | Source |
|---|---|---|
| Tacoma stop-lamp switch has two contacts: STP (E13-16) reads 11-14 V when pressed; ST1- (E13-15) reads 11-14 V released, below 1 V pressed | `listed` | ttguide cruise ECM terminals [1] |
| Skid ECU reads STP (S1-7) and STP2 (S1-45) on the hydraulic-booster version; stop lamps run through a STOP relay the skid ECU controls (STPO) | `listed` | [2] |
| BMW diesel logic: brake-light switch closed (to ground) when pedal not pressed; brake-light test switch closed (to B+) when pressed | `analogy` / `unconfirmed` (DDE5 harness supplier) | [3] |

**Manual diagrams (2026-12-30):** the engine performance diagram shows two contacts (1-2 and 3-4), agreeing with the STP / ST1- reading above. Pins: [../tacoma-wiring.md](../tacoma-wiring.md).

### Targeted findings (2026-12-16)

- E70 CAS3 takes the brake-light switch on KL54 and KL54T (`listed`, BMW ST605 CAS3). **No CAS3 in this build**, so that consumer is gone; the Tacoma certification ECU keeps reading its own stop-lamp switch for start.
- The DDE takes brake light and brake light test hard-wired (N57 analogy X20001/3 and /11, see [05](05-dde.md)).
- LSE90 swap notes wire the DME brake-light pin to the wire going to CAS pin 41 (`unconfirmed` for E70) [4].
- NO/NC logic and voltage levels of the BMW pair: not found; measure the donor switch.
- Tacoma CAN carries brake state from the skid ECU: 0x226 BRAKE_PRESSED and 0x220 BRK1/BRK2 (`dbc`, [../tacoma-can-map.md](../tacoma-can-map.md)). Useful as a monitor, not as the DDE/CAS source.

### BMW dual-switch logic (House of Torque DDE5, `listed`; DDE7.3 `analogy`)

- Brake light switch (NC): closed to ground with the pedal released, open when pressed.
- Brake light test switch (NO): open when released, closed to +12 V when pressed.
- BMW switch pins: 1 = 12 V, 2 = ground, 3 = test switch, 4 = brake light switch.
- Options: fit a genuine BMW switch on the Tacoma pedal alongside the Toyota one, or a converter fed from Toyota STP.
- Wrong wiring here can show up as "won't shift out of P", since the EGS likely takes brake state from DDE 0x0A8.

## Consumers

| Consumer | How it gets brake state |
|---|---|
| DDE | hard-wired, both channels |
| EGS | via DDE CAN 0x0A8 (`dbc`) |
| Shifter node (shift lock) | via 0x0A8, optional backup from XIAO #3 ([10](10-shifter-brake-interlock.md)) |
| Toyota stop lamps, skid ECU | unchanged |

## Concept (`untested`)

```
Toyota STP (NO, +12 V on brake)    --> DDE "brake light test" input (direct, maybe via diode)
Toyota ST1- (NC, +12 V released)   --> NPN/opto inverter --> DDE "brake light" input (to GND when released)
Both lines --> 2 optos --> XIAO#3 (monitor + plausibility log)
Do NOT tap the lamp side of the STOP relay (it is skid-ECU controlled)
```

One switch with two independent contacts keeps the DDE plausibility check meaningful. Optos keep the ESP32s out of the path.

## Failure modes

DDE brake plausibility fault (limp, no cruise). Back-feeding into the Toyota ECU-side wiring. Brake signal lost to the shifter node (lever stays locked, by design).

## Bench tests

- [ ] Confirm STP and ST1- behaviour at the old ECM connector with a meter.
- [ ] Scope both DDE inputs during slow pedal travel; check the crossover window.
- [ ] DDE live data shows both states; no plausibility fault.

## Sources

1. [ttguide cruise ECM terminals (2GR)](https://www.ttguide.net/terminals_of_ecu-1126.html)
2. [ttguide skid control ECU terminals](https://www.ttguide.net/terminals-of-ecu-541.html)
3. [House of Torque DDE5 harness instructions](https://house-of-torque.com/wp-content/uploads/2025/01/Installation-Instructions-Harness-DDE5-WA-v7.pdf)
4. [LSE90 swap wiring information](https://lse90.com/blogs/documentation/lse90-com-swap-wiring-information)
