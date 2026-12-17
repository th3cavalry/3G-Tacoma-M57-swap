# 14 Option: drop the CAS3 (immobiliser removed in DDE and EGS)

> **Decision not made. Nothing here is verified or tested.** This page compares the current baseline (keep CAS3 + JBE) with dropping the CAS3 and running the DDE and EGS with their immobiliser function removed. How the removal is done is deliberately not covered here; it is a flashing job on the owner's own modules. Status words: see [README](README.md).

## Why consider it

- Keeping the CAS3 forces the JBE to stay and adds a private K-CAN stub ([01](01-two-bus-architecture.md)).
- The owner already planned to drop the CAS3 when moving to an 8HP. Doing it now removes two modules and a bus.
- Overseas builders run DDE + 6HP without CAS/JBE as normal practice, usually with an immobiliser delete ([../overseas-swap-notes.md](../overseas-swap-notes.md)).

## What the research says

| Claim | Status | Source |
|---|---|---|
| From the E70 on, the 6HP/8HP mechatronic is part of the EWS4 immobiliser and is mated to the DME/DDE and CAS for the VIN | `listed` | BMW TSB [1] |
| A used or unmatched EGS will not shift out of Park | `listed` / forum | [2][3] |
| Commercial services remove the 6HP28X EGS immobiliser so it runs without the original EWS4/CAS (House of Torque offers this for E70 6HP28X) | `listed` (vendor) | [4] |
| House of Torque's E70 6HP28X loom wires only KL30, KL15, ground and CAN to the DDE | `listed` (vendor, DDE5/6 builds) | [5] |
| On E65/E66/E70 the CAS reads P/N from the EGS over PT-CAN and on a direct wire for start permission | `listed` | BMW SBT [6] |
| The E65 EGS listens for 0x130 terminal status and 0x2FC locking from the CAS | `analogy` | E65 RE repo [7] |
| 15WUP is a plain 12 V line in E9x bench setups | `analogy` | [../e9x-bench-notes.md](../e9x-bench-notes.md) |

## What changes if the CAS3 goes (`untested`)

| Area | With CAS3 (current baseline) | Without CAS3 |
|---|---|---|
| Modules | CAS3 + JBE + private K-CAN | neither; K-CAN gone |
| Buses | PT-CAN, Tacoma CAN, private K-CAN | PT-CAN, Tacoma CAN only |
| KL15 / 15WUP | made by CAS3 | relays from Tacoma IG1/IG2 (15WUP = plain 12 V, unverified on E70) |
| Starting | Tacoma button -> XIAO #3 -> CAS3 button; CAS3 drives KL50 | Tacoma smart key STAR -> BMW starter relay, through a P/N interlock from EGS pin 10 (if the certification ECU still gives STAR without the ECM, see [06](06-cas3.md)) |
| Terminal status on PT-CAN | 0x130 from CAS3 via JBE | gateway sends 0x130 (terminal status only, with counter/checksum) and 0x2FC if the EGS wants it |
| DDE | paired to CAS3; A_S_Start line | immobiliser function removed; KL15 + 15WUP hardwired; CAS-related faults masked |
| EGS | paired to CAS3 + DDE | immobiliser function removed |
| Theft protection | BMW immobiliser + Toyota smart key | Toyota smart key only governs Tacoma power modes; BMW side has none, so add a hidden kill switch (see security note) |
| Matches the later 8HP plan | no | yes |
| Fault risk | CAS/JBE/K-CAN wake and partner faults | 0x130 emulation errors; missing-CAS faults in DDE and EGS |

## Security note (theft protection without the CAS3)

The Tacoma smart key does not protect the M57 on its own:
- On Toyota smart-key systems the certification ECU checks the key, but the **ECM** is what blocks fuel and ignition when the ID code does not match (`listed`, Toyota immobiliser system description [8]; forum summary [9]).
- The Toyota ECM is gone and the DDE does not listen to the certification ECU. So once the BMW immobiliser is removed, nothing on either side blocks the engine.
- The smart key still controls the Tacoma power modes and the start button, so pressing the button without the fob does nothing. But anyone who finds the BMW KL15 / 15WUP and starter relays and jumps 12 V to them can start the engine.

Options (`untested`):

| Option | How | Strength | Cost |
|---|---|---|---|
| **Hidden kill switch (baseline)** | Concealed switch in the BMW KL15/15WUP relay coil circuit and the starter relay coil circuit | Good against casual theft; simple; no software | One more switch to remember; must not cut DDE KL30 (after-run, see [05](05-dde.md)) |
| Key-gated relay coils | Feed the BMW KL15 relay coil from a Tacoma IG relay output that only comes on with a valid fob | Beats button-pushing | Still bypassable at the relay |
| ESP32 gate | XIAO #3 enables KL15 and start only when it sees a valid Tacoma power-on state on CAN | Harder to defeat | Adds a failure point to starting; CAN state can be spoofed by someone determined |

Baseline: hidden kill switch on the KL15/15WUP and starter relay coils, plus the key-gated coil feed. Mount the BMW relays where they are hard to reach.

## Risks and open questions

- The EGS may still expect CAS frames (0x130, 0x2FC) after the immobiliser removal. Bench: run DDE + EGS with only the gateway sending 0x130 and see what faults remain.
- The DDE logs CAS-related faults (start enable, EWS interface). Each needs a mask in the swap library.
- Keep full original flash backups of the DDE and EGS off the repo (the repo already bans dumps), so the change can be reversed.
- Tacoma start path: with the AC60 gone, the Toyota park/neutral switch is gone from the ST relay path; the EGS P/N direct wire must stand in for it either way.
- The House of Torque service covers the 6HP28X only; DDE7.3 support for the same job must be confirmed with whoever does the work.

## Suggested way to decide

1. Bench the current baseline first (CAS3 + JBE + DDE + EGS) and record every frame on PT-CAN, especially 0x130 and 0x2FC.
2. Then, with backups, bench the no-CAS setup with the gateway supplying 0x130. Compare fault lists.
3. Pick the option with fewer faults and fewer modules that still shifts out of Park reliably.

## Sources

1. [BMW TSB: ZF 6HP/8HP replacement, EWS4 (NHTSA)](https://static.nhtsa.gov/odi/tsbs/2015/MC-10147767-9999.pdf)
2. [Bimmerfest: EGS reset after transmission swap](https://www.bimmerfest.com/threads/egs-reset-after-transmission-swap.1472175/)
3. [e90post: N52 compatible ZF transmissions](https://www.e90post.com/forums/showthread.php?t=1878107&page=5)
4. [House of Torque 6HP28X immobiliser removal](https://house-of-torque.com/product/tcu-immobiliser-service/)
5. [House of Torque 6HP loom instructions](https://house-of-torque.com/wp-content/uploads/2024/04/6hp-Loom-Instructions-V1.pdf)
6. [BMW SBT 6-speed automatic (autorepairshq mirror)](https://manuals.autorepairshq.com/BMW/2004/530%20%28E60%29%20L6-3.0L%20%28M54%29/Repair%20and%20Diagnosis/Transmission%20and%20Drivetrain/Automatic%20Transmission%2FTransaxle/Description%20and%20Operation/Part%202)
7. [HeinrichG-V12/E65_ReverseEngineering](https://github.com/HeinrichG-V12/E65_ReverseEngineering/blob/main/README.md)
8. [Toyota engine immobiliser system with smart key (Lexus RX manual, ClubLexus)](https://clublexus.com/forums/attachments/rx-3rd-gen-2010-2015/392480d1469926458-key-not-detected-both-fobs-have-new-batteries-immo-system.pdf)
9. [TacomaWorld engine immobilizer thread](https://tacomaworld.com/threads/engine-immobilizer-system-how-to-disable.823104)
