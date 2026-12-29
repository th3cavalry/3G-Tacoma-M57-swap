# 6HP28 transmission and shifter plug wiring (House of Torque notes)

> **Compare with BMW:** the [2011 35d diagram](e70-35d-wiring.md) feeds the selector and transmission from fused terminal 30G plus the 15WUP wake-up line, not the main relay and ignition listed below. It uses 16-pin numbering (X8532), so the 12-pin numbers here do not carry over.

Pin lists for the engine-bay transmission plug and the electronic shifter plug, as published by House of Torque on their Auto Transmission Wiring page (https://house-of-torque.com/auto-transmission-wiring/). The page shows these as images; this is a hand transcription from a screenshot of the page.

**Status: `listed`.** A vendor's wiring notes, not verified on our donor and not tested. Wire colours were read from small photos. Confirm every pin against the BMW wiring diagram for the donor and a meter before powering. The vendor's text says nothing about message content, only how to wire the plugs.

The vendor sells swap harnesses for the 6HP26 (E53), the 6HP28 (E70 and E60) and the 8HP70 (F-series); for a 6-speed they recommend using the engine and transmission from the same donor so the communication protocol matches.

---

## E70 X5 6HP28, transmission plug (12-pin)

| Pin | Wire | Function (as listed) |
|---|---|---|
| 1 | | Empty |
| 2 | Red | Main relay supply to transmission |
| 3 | Brown | Ground |
| 4 | Violet | Not required |
| 5 | Black | CAN high |
| 6 | Yellow | CAN low |
| 7 | Black | CAN high |
| 8 | Yellow | CAN low |
| 9 | Brown | Ground |
| 10 | Green | Ignition |
| 11 | Blue | LIN bus |
| 12 | White | Not required |

Vendor instructions:
- Pin 2 to an output from the main relay.
- Pin 10 to an ignition source.
- Pins 3 and 9 to a good ground.
- Pin 11 to shifter pin 2.
- CAN wires go to the ECU and the shifter. One pair goes to the ECU and the other pair to the shifter. (They point to their own CAN wiring guide as well.)

## E60 6HP28, engine-bay transmission plug (12-pin)

Different pin order from the E70 plug. Do not mix the two lists.

| Pin | Wire | Function (as listed) |
|---|---|---|
| 1 | Red | Main relay supply to transmission |
| 2 | Brown | Ground |
| 3 | Brown/Purple | Ground |
| 4 | Green | Ignition |
| 5 | Black | CAN high |
| 6 | Yellow | CAN low |
| 7 | Black | CAN high |
| 8 | Yellow | CAN low |
| 9 | Violet | LIN bus |
| 10 | Brown | Ground |
| 11 | Grey | Not required |
| 12 | Blue | Not required |

Vendor instructions: pin 1 to a main-relay output, pin 4 to ignition, pins 2, 3 and 10 to ground, pin 9 to shifter pin 2, CAN wires to the ECU and shifter (one pair each).

## 6HP28 electronic shifter plug (6-pin; E70 and E60)

| Pin | Wire | Function (as listed) |
|---|---|---|
| 1 | Red/Yellow | Main relay supply to shifter |
| 2 | White | LIN bus to transmission |
| 3 | Red | CAN low |
| 4 | Blue/Red | CAN high |
| 5 | Green/Red | Ignition |
| 6 | Brown | Ground |

Vendor instructions: pin 1 to a main-relay output, pin 5 to ignition, pin 6 to ground, pin 2 to the transmission LIN bus, CAN wires to the ECU and transmission.

---

## What this means for our plan

Our plan replaces the BMW shifter with a Toyota shifter read by an ESP32 that sends the shifter messages. These readings are open questions, not conclusions.

- **The shifter has a LIN wire to the transmission.** On both cars the shifter's pin 2 goes to the transmission's LIN pin. So the shifter and transmission talk over LIN as well as CAN. Our earlier research also found the selector position reported over PT-CAN and LIN. Whether the ESP32 must produce anything on LIN, or whether CAN alone is enough, is unknown. This is the main item to settle on the bench or from the donor E70.
- **Two CAN pairs on the transmission plug.** E70 pins 5/6 and 7/8 (E60 pins 5/6 and 7/8) are two CAN pairs. The vendor says one pair goes to the ECU and the other to the shifter. That fits the shifter being its own node. For us, the shifter pair would terminate at the ESP32 and the other pair would join the BMW trunk. Whether the two pairs are separate buses or one bus split into two stubs is not stated.
- **Supply and ignition.** The transmission wants a switched supply from the main relay (E70 pin 2) and an ignition input (pin 10), and the shifter wants the same (pins 1 and 5). The DDE's own main relay is in [DDE7 US wiring](https://github.com/th3cavalry/EDC17CP09-Swap-Library/blob/main/docs/WIRING_E70_DDE7_US.md); which of the fused relay outputs also feeds the transmission is not shown there.
- **Ignition on pin 10 / pin 5.** What counts as an ignition source for a donor-free build is part of the key-switch and wake-up plan in [how-it-works](how-it-works.md), not decided here.
- **Same-donor advice.** The vendor recommends keeping engine and transmission from one donor to avoid protocol mismatches. Ours are from the same E70, so no mismatch is expected on that point.

## Sources

House of Torque, Auto Transmission Wiring page, 6HP28 sections (E70 X5 6HP28x, E60 6HP28, electronic shifter). Screenshot supplied by the repo owner, Dec 2026. Images are not stored in this repo.
