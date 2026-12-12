# Notes from HeinrichG-V12/E65_ReverseEngineering

Source: github.com/HeinrichG-V12/E65_ReverseEngineering. A PT-CAN reverse-engineering project on a 2007 BMW 760Li (E65/E66, MED 9.2.1 engine controller, ZF 6HP26). It holds one markdown file per CAN ID, two Vector BLF logs and a ZF 6HP26 document. It is a different chassis and engine controller from ours (E70, DDE7.3), so everything here is `analogy` until checked on our own bench. No DBC file is in the repo.

Pages read: the README and the docs for 0x0B5 and 0x1A2. The per-ID page for 0x192 (selector switch) could not be read because the fetch service hit its rate limit on two tries; it should be read directly. The logs and the other per-ID pages were not opened.

## What the 6HP26 needs on PT-CAN

The README reproduces the transmission's message list from the ZF document (page 80). It is the closest thing found to a "required inputs" list for our gearbox family.

| Signal | From to | CAN ID |
|---|---|---|
| Selector switch | steering-column switch cluster to EGS | 0x192 |
| Terminal status | CAS to EGS | 0x130 |
| Central locking | CAS to EGS | 0x2FC |
| Engine data | DME/DDE to EGS | 0x1D0 |
| Wheel speeds | DSC to EGS | 0x0CE |
| Torque request | EGS to DME/DDE | 0x0B5 |
| Operating voltage | power module to EGS | 0x3B4 |
| Braking request (EMF), stationary consumers, display data, check-control | various | no ID listed |

Notes:
- In the E65 the selector frame comes from the steering-column switch cluster; in the E70 it is the electric selector lever. Our notes already carry 0x192 and 0x198 as unconfirmed.
- The repo's status table calls 0x192 "partially decoded" and 0x1D2 (display gearbox data) "TBD", so the two frames the shifter ESP32 depends on are the least documented ones.

## What this means for our build `untested`

- Native, because the donor CAS and DDE stay: 0x130 and 0x2FC (CAS), 0x1D0 and the engine torque frames (DDE).
- Ours to supply: 0x0CE wheel speeds and 0x1A0 speed (from the Tacoma ABS, through the gateway); 0x192 and the display/data frames (shifter ESP32); 0x3B4 operating voltage, because there is no power module in the truck. Check whether the transmission or DDE complains when 0x3B4 is missing; if so, emit it from the gateway.
- The EGS sends its torque request 0x0B5 to the DDE; the DDE must accept it (it is native on both ends).
- Braking request from the parking-brake module has no ID listed. Check whether the EGS needs it for park or hill-hold behaviour with the EMF removed.

## Message layouts that were readable

- 0x0B5 (torque request, sent every 10 ms): bits 0-7 checksum, bits 8-11 alive counter, bits 12-23 requested torque (12-bit signed, 0.5 Nm per step), bits 24-35 adjusted requested torque, bits 36-47 status fields (torque request, gearbox overtemperature, start-up torque limit, OBD status, overtemperature error), bits 48-55 gearbox torque draw (1 Nm per step), bits 56-63 gearbox temperature (1 degC per step, offset 40). Intel bit order. The checksum algorithm is not documented on the page.
- 0x1A2 (sent every 20 ms, DLC 4): only signal read is turbine-side RPM in the first 16 bits (0.125 per step, offset 6). Bytes 2 and 3 undescribed; page does not state the sender.

## Full ID table in the README (sender, decode status)

Torque frames 0x0A8, 0x0A9, 0x0AA (DME, fully decoded); 0x0B5 EGS torque request, 0x0B6 DSC torque request, 0x0B7 ACC torque request (fully decoded); 0x0BA EGS transmission data 1 (fully decoded); 0x0CE wheel speed (DSC), 0x130 terminal status (CAS), 0x194 cruise operation, 0x19E DSC status, 0x1A0 speed, 0x1A2 transmission data 2, 0x1B4 cluster status, 0x1B5 A/C heat flow, 0x1B6 engine heat flow, 0x1D0 engine data, 0x310 outside temperature and time, 0x330 mileage, 0x332 RPM range display, 0x334 and 0x3B4 power management voltages, 0x380 VIN, 0x38E starting speed (all fully decoded); 0x192 selector switch, 0x0C4 steering angle, 0x200 cruise speed, 0x381 oil dipstick, 0x388 vehicle type, 0x326 damper program (partial); 0x1D2, 0x322, 0x398, 0x0CA, 0x0CB, 0x190, 0x0AD (TBD).

## Next steps

- Read the per-ID pages for 0x0BA, 0x0CE, 0x1D0, 0x3B4, 0x130 and 0x192 and compare against our E70 captures. Open the BLF logs in SavvyCAN to see real timing and counters.
- Add anything confirmed to [can-reference](can-reference.md), labelled `dbc`-equivalent (E65) until seen on the E70.
