# Notes from the E9x bench setup thread

Source: a five-page SpoolStreet forum thread, "e9x bench setup" (2020-2025), saved by the owner and read in full. It is about powering and testing E9x modules on a table, so it is E9x (JBBR / CAS3), not E70, and the posters are hobbyists. Labels: `forum` = a poster says so; `analogy` = different chassis than ours; `untested` = not tried on this build.

## What was recorded, and what was left out

The thread also covers CAS firmware and EEPROM swapping, VIN and mileage editing, key cloning and removing the ELV. None of that is recorded here; this build keeps the genuine donor CAS3 and keys, and does not touch that area. The terminal-status byte sequences that one poster uses to stand in for the CAS are also not copied, because we keep the CAS.

## Bus layout in the E9x junction box

- `forum` The junction box (JBBR/JBBF) gateways three buses: PT-CAN (DDE, DSC, EPS, EKP, EDC), K-CAN (CAS, KOMBI, CIC, CID, ZBE, climate, airbags, FRM, PDC and so on) and F-CAN (SZL, which needs the DSC as its gateway; passthrough in the JBBR). The thread gives K-CAN as 100 kbit/s and PT-CAN and F-CAN as 500 kbit/s. In TIS wiring, a plain "CAN" label means K-CAN.
- `forum` Two posters confirm the whole bench works with only CAS + junction box + the module under test; the K-CAN pair of the CAS goes to the junction box, and the OBD port taps K-CAN and the ignition wake-up line.
- `analogy` One poster notes that someone with E60-style hardware (body-gateway module instead of a junction box) needed only the module's supply pins and the wake-up pin to get PT-CAN and K-CAN bridging; the other pins feed windows, locks and mirrors.
- Relevance: on our build the PT-CAN trunk is the only BMW bus we run, so the K-CAN to PT-CAN bridging that the junction box does becomes our gateway's job for anything the DDE needs from K-CAN modules (CAS, KOMBI, climate).

## Wake-up, power and what PT-CAN modules need

- `forum` Terminal 15 wake-up (15WUP) is just a constant 12 V. Without it the DSC did not appear on PT-CAN at all; with it, it did. Shorting the junction box PT-CAN termination pins together made no difference. DME, FRM and EKP were not needed for PT-CAN to work.
- `forum` One bench junction box (JBBF) shut its own power off after about 30 minutes when there was no matching CAS and key; holding 12 V on one of its pins kept it on. Pin not stated.
- `forum` A DSC that could be read but not coded turned out to be a poor power connection; it showed an under-voltage fault until fixed. Lesson for our bench: check module supply at the connector before debugging CAN.
- Relevance: the Tacoma IG2 driving KL15 WUP is consistent with this. Confirm on our bench that the 6HP28 controller and DDE both wake from a plain 12 V on that line.

## Frames, counters and checksums

- `forum` Terminal status is frame 0x130, sent about every 100 ms, with a rolling alive counter and a checksum in the last byte. A second frame, 0x26E on K-CAN, carries ignition stage in the E9x. Timing has to be right or modules ignore it. One poster successfully woke only a DSC this way.
- `forum` Engine frames 0x0A8, 0x0A9 and 0x0AA each carry an alive counter in the low nibble of byte 1 and a checksum in byte 0. One poster reports that the 0x0A8 checksum is the sum of bytes 1-7 plus the CAN ID (0xA8), modulo 0xFF, with results 2, 9 and 11 skipped by adding one. Treat as unverified; the poster's other checksum variant was wrong for this frame.
- `forum` The same poster found that the DSC and cluster raise faults for each missing engine frame until the counters and checksums are right.
- `forum` Other frames seen: 0x380 carries the last seven characters of the VIN as ASCII; 0x330 carries mileage (not decoded). These matter only if we emulate the KOMBI; we do not plan to.
- Relevance: the DDE is the sender of 0x0A8 / 0x0A9 / 0x0AA in our build, so those are native. The reverse direction is ours: the frames the DDE expects from the DSC (wheel and vehicle speed, torque limit) will probably need the same style of counter and checksum. Gather the exact rules from a donor log before building the gateway's output frames. `untested`

## Bench practice worth copying

- Use a stand-in cluster to see what state the system thinks it is in (on, stage 1, stage 2, start). A scrap KOMBI or any cluster that wakes from the same terminal frames is enough.
- Use OEM connectors wherever possible; the pin numbers in the thread are for E9x only and vary by year, so check the wiring diagram for the E70 before wiring anything.
- Several posters used 12 V 20-33 A bench supplies. DSC and DDE bench work needs a stable supply (under-voltage faults block coding).
- Three of five pages of the thread are about CAS/key topics we do not use. The useful content for this build is in the first three pages and the last page.

## What this does not tell us

- E70 CAS3 / JBE pinouts. The thread's CAS and junction-box pin tables are E9x.
- Anything about the 6HP28 controller or the transfer case. The thread never covers them.
- Whether the E70 uses the same 0x130 layout. The E70 notes in [can-reference](can-reference.md) carry it as unconfirmed.
