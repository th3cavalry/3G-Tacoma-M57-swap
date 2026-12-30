# 3G Tacoma M57 Swap

Single place to track everything about putting a BMW M57 diesel drivetrain from a 2011 X5 35d (E70) into a 2016 Toyota Tacoma TRD Sport 4x4 (3rd gen).

**Status: planning.** Nothing in this repo has been bench-tested yet. Every claim is labelled with how much we trust it (see [Conventions](#conventions)).

---

## Build at a glance

| | |
|---|---|
| Chassis | 2016 Tacoma Double Cab TRD Sport 4x4, 3.5L 2GR-FKS removed, Toyota ECM removed |
| Donor | 2011 BMW X5 35d (E70). Two complete drivetrains on hand |
| Engine | US-market BMW M57, the only M57 version used in the USA. DDE7.3 = Bosch EDC17CP09, run standalone |
| Transmission | BMW ZF 6HP28 with its GS19D controller |
| Transfer case | BMW ATC700, controlled by an ESP32 |
| Shifter | Toyota shifter read by an ESP32 that emulates the BMW side for the transmission controller |
| Fuel | Undecided. Option: keep the BMW fuel pump module and have it control the external Bosch 044 pump |
| Starting | Tacoma push-button start kept. **No CAS3**: Tacoma IG drives the BMW KL15/15WUP relay and the Tacoma STAR output drives the BMW starter through an EGS P/N interlock, both behind a hidden kill switch (see [docs/subsystems/06-power-and-start.md](docs/subsystems/06-power-and-start.md)) |
| A/C | Tacoma manual controls kept; Tacoma amplifier switches the clutched BMW compressor, DDE can veto, an ESP32 drives the control valve (see [docs/subsystems/13-air-conditioning.md](docs/subsystems/13-air-conditioning.md)) |
| Cruise | Factory Tacoma stalk kept, translated to BMW 0x194 (see [docs/subsystems/15-cruise-control.md](docs/subsystems/15-cruise-control.md)) |
| Kept from donor | DDE, engine, 6HP28 + controller, transfer case. **CAS3, JBE and keys not used**: immobiliser removed in the DDE and EGS (see [docs/subsystems/14-immobiliser-and-security.md](docs/subsystems/14-immobiliser-and-security.md)) |
| Use | Off-road only (Baja / trophy sand dune race truck), but it should still be comfortable, so NVH matters in the mount and driveline choices |

## Architecture

The Tacoma network stays as it is, minus the ECM. The BMW parts get their own CAN trunk. One gateway sits between the two and is the only thing connected to both.

```
 BMW PT-CAN trunk                                      Tacoma CAN (stock, ECM removed)
 ----------------                                      -----------------------------
 DDE7.3 (EDC17CP09) --+                                 Instrument cluster
 6HP28 controller  ---+                                 ABS / VSC
 (EKP, optional) -----+-- [ ESP32-CAN-X2 gateway ] --   Body modules
 Shifter ESP32  ------+
 Transfer-case ESP32 -+
```

Rule for every BMW module that is no longer in the truck: **emulate it** (the gateway or an ESP32 sends what the DDE/transmission expects) or **ignore it** (its CAN timeout/fault is neutralised in the DDE). The DDE can be modified, so most body modules are ignored. The transmission controller's logic is not modified (only its immobiliser function is removed), so anything it needs has to be supplied.

Full per-subsystem baseline (unverified): [docs/subsystems](docs/subsystems/README.md).

## Repo map

| File | What's in it |
|---|---|
| [docs/parts-manifest.md](docs/parts-manifest.md) | Master list of components: drivetrain, fuel, oiling, exhaust, electrical, pedal, firmware, ECU. Includes open conflicts |
| [docs/build-plan.md](docs/build-plan.md) | Goals, hardware, architecture decisions, what was considered and dropped |
| [docs/donor-pull-list.md](docs/donor-pull-list.md) | What to take out of the donor before it is scrapped, adjusted for this build |
| [docs/how-it-works.md](docs/how-it-works.md) | How the donor start sequence, selector, transfer case, DDE and Toyota meter signals behave, and what each means for the swap |
| [docs/subsystems/](docs/subsystems/README.md) | Ground-floor baseline for every subsystem: buses, ABS to BMW, wheel speed, 4x4/ATC700, DDE, CAS3, EGS, chassis integration, brake, interlock, pedal/fuel, controller allocation, A/C. **Wiring unverified and untested** |
| [docs/gateway-frame-plan.md](docs/gateway-frame-plan.md) | Which frames each side needs: translate vs emulate vs mask, priorities, open items |
| [docs/testing/](docs/testing/README.md) | Detailed test criteria in five phases (Tacoma in-vehicle, donor teardown, BMW bench, gateway/nodes, integration) and the results log |
| [docs/tacoma-can-map.md](docs/tacoma-can-map.md) | 3rd gen Tacoma CAN frames from the community DBC: what the gateway must send in place of the ECM, and what it reads |
| [docs/overseas-swap-notes.md](docs/overseas-swap-notes.md) | What overseas M57 swaps (Land Rover, Patrol, Ranger, Land Cruiser) teach about wiring, power, brake, CAN and products |
| [docs/shifter.md](docs/shifter.md) | Rough draft of the shifter setup: retained Toyota range switch, XIAO ESP32-S3 pin plan, signals, bench checklist. **Wiring unverified and untested** |
| [docs/e9x-bench-notes.md](docs/e9x-bench-notes.md) | What a long E9x bench-setup forum thread says about bus layout, wake-up, counters and checksums, and power faults |
| [docs/e65-pt-can-notes.md](docs/e65-pt-can-notes.md) | E65 PT-CAN reverse-engineering repo: the 6HP26's required message list and decoded layouts |
| [docs/e70-35d-dde-keep-depin.md](docs/e70-35d-dde-keep-depin.md) | DDE, transmission, transfer case, A/C, fan and starting wire colours, with keep / depin status |
| [docs/wiring-draft.md](docs/wiring-draft.md) | **Start here for wiring:** rough draft of how all the BMW electronics connect into the Tacoma |
| [docs/tacoma-wiring.md](docs/tacoma-wiring.md) | Tacoma starting, charging, CAN, pedal, cruise, brake switch and A/C wiring |
| [docs/modules.md](docs/modules.md) | Every donor module: keep / replace / disable, the frames and DDE faults tied to it |
| [docs/can-reference.md](docs/can-reference.md) | CAN IDs, bus notes and fault codes collected so far, with confidence levels |
| [docs/vehicles.md](docs/vehicles.md) | Donor and chassis details, baseline of the Tacoma before the swap |
| [docs/todo.md](docs/todo.md) | Open items and the order to do them in |
| [docs/research-sources.md](docs/research-sources.md) | Links worth keeping, and what each is good for |
| [docs/journal.md](docs/journal.md) | Dated log of decisions and changes |

## Related repos

| Repo | Role in this build |
|---|---|
| [ESP32-S3-CANBUS-Gateway](https://github.com/th3cavalry/ESP32-S3-CANBUS-Gateway) | Generic CAN-to-CAN translation firmware for the Autosport Labs ESP32-CAN-X2. This swap is one profile inside it. |
| [EDC17CP09-Swap-Library](https://github.com/th3cavalry/EDC17CP09-Swap-Library) | Which donor modules the DDE expects, what it logs when they are gone, how each is disabled or replaced |
| [EDC17CP09-Master-XDF-Library](https://github.com/th3cavalry/EDC17CP09-Master-XDF-Library) | TunerPro XDF definitions for BMW EDC17CP09 ECUs, plus the Python XDF generator tools |
| [CAN_Decoding](https://github.com/th3cavalry/CAN_Decoding) | Fork of a community 3rd gen Tacoma HS-CAN DBC |
| [Tacoma-ATC700-Standalone](https://github.com/th3cavalry/Tacoma-ATC700-Standalone) | Transfer-case controller firmware draft (XIAO) |

The gateway and swap library are written to be useful for other people's swaps. This repo is the opposite: it is specific to this truck and tracks everything, including the parts that don't belong in the generic repos.

## Conventions

- **Status words:** `untested` (nothing tried on real hardware), `listed` (named in a published source), `dbc` (taken from a community CAN database for a related chassis), `verified` (confirmed on our own bench or truck), `unconfirmed` (secondary or AI-generated source, or sources disagree; do not wire from it). Everything is `untested` today. In [how-it-works](docs/how-it-works.md) and the subsystem pages, `analogy` marks facts from a different chassis.
- **No dumps, logs with VINs, or personal data** are committed. `.gitignore` blocks `*.bin` and `logs/`.
- **Add a source** next to any claim about a CAN ID, pin or fault code.

## Donor options

See [docs/donor-build-sheet.md](docs/donor-build-sheet.md) for the donor's factory options and which ones affect the swap.
