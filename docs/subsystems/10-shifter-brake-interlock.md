# 10 Shifter brake interlock

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

Works with [../shifter.md](../shifter.md) (XIAO #1, shift-lock MOSFET on D10).

## Goal

The Toyota lever stays locked in P until the brake is pressed with KL15 on, like factory. The EGS enforces its own P/brake logic; this is the second layer.

## Logic (`untested`)

- **Brake source:** DDE CAN 0x0A8 (as in shifter.md). Optional backup: XIAO #3 reads the stop-lamp optos ([09](09-brake-pedal.md)) and sends a private PT-CAN frame.
- **Unlock** only when brake = pressed **and** KL15 on **and** range switch reads P.
- **Fail-safe:** if brake state is unknown or stale (over 200 ms), the solenoid stays de-energized, so the lever stays locked in P.
- Manual release: the Toyota shift-lock override slot stays usable.
- Brake source alternative: a hard-wired STP input on XIAO #1 if a pin is freed (e.g. by an I/O expander). Simpler and independent of CAN.

## Failure modes

Node or bus dead: lever locked (use override). Stuck-on MOSFET: lever free without brake; the EGS still enforces its own brake rule.

## Bench tests

- [ ] Kill PT-CAN while in P; lever stays locked.
- [ ] Press brake; unlock latency under 100 ms.
- [ ] Release brake while moving the lever out of P; confirm behaviour matches factory.
