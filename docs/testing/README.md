# Testing and verification plan

Every pin, frame and wiring idea in this repo is `untested`. This folder defines how each one gets proven. A claim only becomes `verified` when its test here has passed and the result is logged.

## Constraints that shape the order

- **The Tacoma stays whole and driven until swap day.** Toyota-side captures, measurements and even "ECM unplugged" tests are done on the running truck, parked, and are fully reversible.
- **The E70 donor has no power and is being stripped.** No running-car BMW logs are possible. Donor work is unpowered (continuity, labels, part numbers). Anything that needs power happens on a bench supply after the parts are pulled.

## Phases

| Phase | Where | Page |
|---|---|---|
| A | Tacoma, running and parked, before the swap | [A-tacoma-in-vehicle](A-tacoma-in-vehicle.md) |
| B | Donor teardown, no power | [B-donor-teardown](B-donor-teardown.md) |
| C | BMW modules on a bench supply | [C-bmw-bench](C-bmw-bench.md) |
| D | Gateway and ESP32 nodes (bench, then Tacoma with ECM unplugged) | [D-gateway-and-nodes](D-gateway-and-nodes.md) |
| E | After the swap, in the truck | [E-integration](E-integration.md) |

Phases A and B can run in parallel. C needs B. D needs A captures (and C for the BMW side). E needs everything.

**Do before anything that cannot be undone:** A-1 to A-6 (Toyota captures, ECM-unplugged inventory, start-path behaviour) and C-2 (original DDE/EGS flash backups).

## Test entry format

Each test has:
- **ID and goal**: what it proves, and which doc page claim it settles.
- **Needs**: tools, parts, prerequisites.
- **Steps**.
- **Pass**: measurable criteria. Anything outside them is a fail or a finding to record.
- **Record**: what to save (photo, log file name, values).

## Logging results

- Add one line per test run to [results.md](results.md): date, test ID, pass/fail, link to data, notes.
- Raw captures go in `logs/` locally (already gitignored). Commit only cleaned, VIN-free summaries.
- When a test passes, change the matching claim in the docs from `untested` / `analogy` to `verified`, with the date and test ID.

## Equipment

| Item | Used for | Notes |
|---|---|---|
| CAN logger, two channels | A, C, D, E | The ESP32-CAN-X2 in listen-only mode works; or XIAO + SN65HVD230. SavvyCAN or similar for viewing |
| Digital multimeter with min/max | all | |
| Oscilloscope, 2 channels minimum | A-5, A-9, C, D | NE pulse, lock sensor, CAN edges |
| Back-probe pins, breakout leads | A, B | never pierce insulation |
| Bench supply 13.5 V, 20 A+, adjustable current limit | C, D | plus a car battery for high-current loads |
| Fuses, relays, 120 ohm resistors, Deutsch connectors | C, D | |
| Toyota Techstream (Mini-VCI or similar) | A | data lists, DTCs, active tests (MIL, etc.) |
| BMW ISTA / INPA with K+DCAN cable | C, E | DDE and EGS fault memory, live data |
| Flash tool for DDE/EGS reads | C-2 | whatever the chosen immobiliser service uses or approves |
| Thermocouple / IR thermometer | C, E | node and relay temperatures |

## Safety rules for every test

- Disconnect the battery negative before unplugging or plugging any ECU connector. Never unplug airbag connectors with power on.
- With the Tacoma ECM unplugged the engine cannot start; still keep the truck in P with the parking brake on and wheels chocked.
- Bench: fuse every supply, current-limit the PSU, keep a manual disconnect within reach.
- Never cut DDE KL30 while it is awake (after-run).
- Starter and ATC700 motor tests: secure the part, keep hands clear, short bursts only.
