# 14 Immobiliser removal and security

> **Decided (2026-12-16): no CAS3.** Nothing here is verified or tested. How the immobiliser removal is done is not covered in this repo; it is a flashing job on the owner's own DDE and EGS. Status words: see [README](README.md).

## Why

- Keeping the CAS3 forced the JBE and a private K-CAN stub to stay ([01](01-two-bus-architecture.md)). Too much hassle and too many failure points.
- The CAS3 was always meant to go with the later 8HP move.
- Overseas builders routinely run DDE + 6HP without CAS/JBE ([../overseas-swap-notes.md](../overseas-swap-notes.md)).

## What the research says

| Claim | Status | Source |
|---|---|---|
| From the E70 on, the 6HP/8HP mechatronic is part of the EWS4 immobiliser and is mated to the DME/DDE and CAS for the VIN | `listed` | BMW TSB [1] |
| An unmatched EGS will not shift out of Park | `listed` / forum | [2][3] |
| Commercial services remove the 6HP28X EGS immobiliser so it runs without the original EWS4/CAS | `listed` (vendor) | [4] |
| House of Torque's E70 6HP28X loom: permanent 12 V, ignition 12 V, ground, CAN and the shifter | `listed` (vendor) | [5] |

## Requirements

- Immobiliser removed in **both** the DDE and the EGS. Confirm with the service that DDE7.3 (EDC17CP09) and GS19D are supported.
- Full original flash backups of both modules, stored off the repo (the repo bans dumps).
- DDE calibration: mask CAS-related faults (start enable, EWS interface, 0x130 timeouts if the gateway does not supply it). Add each to the swap library as it shows up on the bench.

## Security (theft protection)

The Tacoma smart key does not protect the M57 on its own:
- On Toyota smart-key systems the certification ECU checks the key, but the **ECM** is what blocks fuel and ignition when the ID code does not match (`listed`, Toyota immobiliser description [6]; forum summary [7]).
- The Toyota ECM is gone and the DDE does not listen to the certification ECU. With the BMW immobiliser removed, nothing blocks the engine.
- The smart key still controls the Tacoma power modes and the start button. Anyone who finds the BMW KL15 / 15WUP and starter relays and jumps 12 V to them can still start the engine.

| Option | How | Strength | Cost |
|---|---|---|---|
| **Hidden kill switch (baseline)** | Concealed switch in the BMW KL15/15WUP relay coil and starter relay coil circuits | Good against casual theft; simple | Must never cut DDE KL30 (after-run, [05](05-dde.md)) |
| **Key-gated relay coils (baseline)** | BMW KL15 relay coil fed from a Tacoma IG output that only comes on with a valid fob | Beats button-pushing | Bypassable at the relay |
| ESP32 gate | XIAO #3 enables KL15 and start only with a valid Tacoma power-on state on CAN | Harder to defeat | Adds a failure point; spoofable by someone determined |

Baseline: hidden kill switch + key-gated coils, BMW relays mounted where they are hard to reach.

## Sources

1. [BMW TSB: ZF 6HP/8HP replacement, EWS4 (NHTSA)](https://static.nhtsa.gov/odi/tsbs/2015/MC-10147767-9999.pdf)
2. [Bimmerfest: EGS reset after transmission swap](https://www.bimmerfest.com/threads/egs-reset-after-transmission-swap.1472175/)
3. [e90post: N52 compatible ZF transmissions](https://www.e90post.com/forums/showthread.php?t=1878107&page=5)
4. [House of Torque 6HP28X immobiliser removal](https://house-of-torque.com/product/tcu-immobiliser-service/)
5. [House of Torque 6HP loom instructions](https://house-of-torque.com/wp-content/uploads/2024/04/6hp-Loom-Instructions-V1.pdf)
6. [Toyota engine immobiliser with smart key (Lexus RX manual, ClubLexus)](https://clublexus.com/forums/attachments/rx-3rd-gen-2010-2015/392480d1469926458-key-not-detected-both-fobs-have-new-batteries-immo-system.pdf)
7. [TacomaWorld engine immobilizer thread](https://tacomaworld.com/threads/engine-immobilizer-system-how-to-disable.823104)
