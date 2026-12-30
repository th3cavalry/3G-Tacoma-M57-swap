# 15 Cruise control

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Goal (owner decision)

Keep the factory Tacoma cruise stalk. An ESP32 reads it and sends the BMW cruise stalk message, 0x194, to the DDE, including its counter and checksum. The donor has S544 (cruise with brake function).

## Toyota stalk resistances (`listed`, meter the truck's own stalk)

| Stalk action | Resistance on CCS |
|---|---|
| +RES | 235-245 ohm |
| -SET | 617-643 ohm |
| CANCEL | 1509-1571 ohm |

Source: [ttguide ECM terminals (2GR, radar cruise page)](https://www.ttguide.net/terminals-of-ecu-1152.html). The main ON/OFF button also needs to be captured.

Manual diagram (2026-12-30): the stalk ladder reaches the ECM side through the spiral cable as pin 1 CCS (BLK) and pin 2 ECC (WHT/BLK).

## Limits and safety

- The "brake function" of S544 relies on BMW stability control, which this build does not have. Do not count on downhill braking.
- Before using cruise on the move, prove that the DDE sees the brake pedal and cancels ([09](09-brake-pedal.md)).
- A lost or stuck stalk signal must result in cruise off.

## Bench tests

- [ ] On a running E70, log 0x194 for every stalk movement.
- [ ] Meter every Tacoma stalk position.
- [ ] Confirm the DDE accepts generated 0x194 (counter and checksum).
- [ ] Confirm brake cancel.
