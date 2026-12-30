# 11 Accelerator pedal and fuel pump (brief)

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Accelerator

- **Baseline:** mount the BMW pedal module in the Tacoma with an adapter bracket. No signal translation, native DDE plausibility (`untested`).
- **Fallback:** a dual-channel analog conditioner (op-amp, ratiometric to the DDE 5 V reference) mapping Toyota VPA/VPA2 to the BMW tracks (second BMW track about half the first, see [how-it-works](../how-it-works.md) section 5).
- **Never** put an ESP32 DAC in the throttle path.
- Second fallback (repo option): change the DDE plausibility to accept the Toyota pedal.

Tacoma pedal and E70 DDE pedal pins are listed in [../tacoma-wiring.md](../tacoma-wiring.md).

## Fuel pump

- Decision still open (see [todo](../todo.md)).
- If the BMW EKP is kept: it sits on PT-CAN and supplies 0x335. On an E9x it carried a PT-CAN terminator (`analogy`); ohm it and plan termination around it ([01](01-two-bus-architecture.md)).
- If dropped: mask 49B8 and drive the Bosch 044 pumps from a DDE-switched relay.
- Overseas practice (House of Torque, MW Machines): an ignition-relay pump is simpler and one less failure point; DDE6-era CAN pump modules often are not used. Suggested start: ignition relay + 49B8 mask, try the EKP later.
- Pedal: EDC17CP09/CP45 analogy pins 29/18/38/28/23/39 to pedal pins 6/1/5/4/2/3 (Fekzen). Builders mount the BMW pedal sensor on the host throttle assembly (Fusion Fab adaptor).

## Bench tests

- [ ] Ohm the donor pedal connector; record both track voltages at rest and full travel.
- [ ] Ohm the EKP between its CAN pins.
