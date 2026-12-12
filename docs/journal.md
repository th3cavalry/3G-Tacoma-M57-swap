# Journal

Newest first.

## 2026-12-12

- Merged a memory export from another assistant into [parts-manifest](parts-manifest.md): oiling, fuel, exhaust, pedal conditioning, push-button start, firmware scope. Listed where it disagrees with earlier notes (intended use, shifter location, engine code) instead of choosing silently.
- Created this repo to track the whole swap in one place.
- Reviewed a forwarded email from July 2026 with E9x bench, CAN and wiring-diagram links. The sites blocked automated access, so searched the open web for E9x CAN documentation and recorded the useful frames in [can-reference](can-reference.md).
- Pulled project context from earlier notes and chats into the docs here.

## 2026-12-11

- Gateway repo restructured into a generic engine plus one profile folder per swap. This swap has a skeleton profile (`bmw-m57_toyota-tacoma-3g`) marked experimental.
- Added vehicle files in the gateway repo for the X5 35d donor and the Tacoma, with a capture worksheet for logging both buses.
- Drafted the module list in the swap library (one file per donor module) and marked everything untested. Found six CAN-related DDE fault codes in the dump's fault table. Class-byte meanings still unknown.
- Removed the dumps and XDF from the swap library, renamed it from the EWS-delete repo, and rewrote its README around standalone operation.
- Decision: the CAS stays because the 6HP28 needs it. DDE will be made standalone by neutralising faults for missing modules.
- Decision: shifter and transfer-case control go on ESP32s, wheel speed / ABS / TC translated to the BMW bus by the gateway.

## Earlier (2026)

- Chose to swap an M57 into the 3rd gen Tacoma. Early wiring options included aftermarket ECUs; the plan later settled on the donor DDE.
- Nov 2026: reviewed Tacoma engine logs as a baseline (see [vehicles](vehicles.md)).
