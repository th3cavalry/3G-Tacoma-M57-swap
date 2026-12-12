# Research sources

## Shared by a collaborator (July 2026, forwarded Dec 12, 2026)

A contact built an E90 335d (EDC17 / DDE7, US 2011) bench setup and shared these. The pages blocked automated access when we tried to open them, so their contents have not been reviewed from here. The wiring-diagram site needs a login; credentials are deliberately not stored in this repo.

- E9x bench setup thread (spoolstreet.com): how to power and test several modules on a bench. Notes that the KOMBI is the cluster and the CIC is the radio display, which also feeds HVAC and some accessories. Search snippets show it also covers K-CAN module lists, pinouts and CAS bench tips.
- E90 CAN bus project thread (bimmerforums.com, page 8): described as full of CAN messages. Earlier pages cover bench-testing a cluster and finding what the DME sends.
- newtis.info TIS wiring diagrams for the E90 335d LIM (EDC17 / DDE7, US 2011). Login required. Component names are not always conventional.

The collaborator's open question was whether to use the aftermarket-ECU route or a CAN gateway, assuming an aftermarket ECU would be easier to tie other systems into.

## CAN databases and code

- dzid26 opendbc-BMW-E8x-E9x (GitHub): DBC files for E8x/E9x buses.
- nberlette bmw-dbc (GitHub): E90 and E39 K-CAN and PT-CAN definitions.
- rusEFI can_bmw.h: E46 and E90 message IDs with periods.
- rusEFI E65 CAN bus wiki and forum thread: PT-CAN and local bus message lists.
- MaxxECU BMW E9x OEM CAN protocol page: what an aftermarket ECU must send to keep an E9x dash happy, including forwarding transmission messages across buses.
- veikkos e90-can-cluster and the Arduino forum threads "Controlling BMW E90 instrument cluster": driving a cluster with Arduino and MCP2515. Several users report the cluster not waking when the ignition frame is replayed without a moving counter.
- brent-stone CAN_Reverse_Engineering (GitHub): tooling for decoding unknown CAN logs.
- iDoka awesome-automotive-can-id and JJToB Car-CAN-Message-DB: indexes of public CAN databases.

## Bench and module references

- bimmerforums E90 CAN bus project (E60/E65/E87) by Thaniel and others: bench setups for engine swaps, the JBE as gateway, which DME message reaches the KOMBI.
- Quarkslab connected-car test bench slides: general method for wake-up frames and bench gateways.
- BMW ST502 E90 training PDFs on archive.org (E90 complete vehicle, driver information systems).
- workshop-manuals.com xDrive (E53/E70/E83) transfer-case pages.
- e90post threads on the A/C load message and CAN decoding.

## Hardware

- Autosport Labs ESP32-CAN-X2 product page.
- collin80/esp32_can library: drives the S3's built-in controller and the MCP2515.
- SavvyCAN with GVRET-format loggers for capturing and reverse-engineering both buses.
