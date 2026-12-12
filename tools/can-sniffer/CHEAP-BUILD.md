# Low-cost sniffer build (for a unit you may never get back)

A single-bus listen-only sniffer from a generic ESP32-S3 dev board and a 3.3 V CAN transceiver module. Both parts are commodity boards that normally cost a few dollars each (check current prices). The firmware is the same as the X2 build in this folder; only the pin wiring and the PlatformIO environment differ. **Not tested on hardware**, like the rest of this folder; build one and test it on the Tacoma before shipping it.

## Parts per unit

- 1 x ESP32-S3 dev board (an ESP32-S3-DevKitC-1 style board with GPIO6, GPIO7 and GPIO0 broken out, and a native USB-C port). Buy the boards with the chip variant in the listing so the flash and PSRAM do not matter; this build does not use PSRAM.
- 1 x CAN transceiver module that runs from 3.3 V, such as an SN65HVD230 breakout (VP230 / SN65HVD230 boards are common). Avoid 5 V-only TJA1050 boards on the 3.3 V pins.
- 4 dupont jumper wires (female to female) for the board-to-module link.
- 3 flexible wires with back-probe pins or a connector that fits the tap point, for CAN-H, CAN-L and ground.
- 1 USB-C data cable. (Power comes from the laptop, so no fuse or 12 V wiring is needed. That is deliberate: nothing from the car's power touches the board.)
- Optional: heat shrink and hot glue so nothing shakes loose in the mail.

Build two if you want a spare, since they are cheap.

## Wiring (matches the X2 pin numbers, so the firmware needs no changes)

| ESP32-S3 pin | Transceiver pin |
|---|---|
| 3V3 | VCC (3.3 V) |
| GND | GND |
| GPIO7 | TXD (the module's D / CTX input) |
| GPIO6 | RXD (the module's R / CRX output) |

The transceiver's CAN-H, CAN-L and GND go to the car. Check the module's markings; names vary (D/R vs TXD/RXD). If the module has an Rs or S pin, tie it to ground for normal high-speed mode.

The transmit pin is wired because the transceiver module expects it, but the firmware never drives it (listen-only mode, no transmit queue).

## Remove the termination resistor

Many SN65HVD230 boards have a 120 ohm resistor fitted across CAN-H and CAN-L (some with a solder jumper). A tap mid-bus must not add 120 ohm. With the board unpowered, measure across the CAN-H and CAN-L pads: about 120 ohm means a resistor is fitted. Remove it or cut the jumper, then confirm the reading is open.

## Flash and test

1. `pio run -e s3-single-bus -t upload` from `tools/can-sniffer`. Use the board's native USB port. If the monitor is silent, change `ARDUINO_USB_CDC_ON_BOOT` in `platformio.ini` to 0 and use the UART port.
2. `python3 sniff_log.py --scan1` with the board wired to the Tacoma's OBD-II port (CAN-H pin 6, CAN-L pin 14, ground pin 4 or 5), key on. It should report 500 kbit/s and frames should climb.
3. The second channel will print `can1 ... FAILED` in the status line. That is expected on this build; ignore it. To look at K-CAN with this board, send `b1 100` (or run `python3 sniff_log.py --b1 100`).
4. Check the log file looks like `(12.345678) can0 1A0#...`.

## What this build gives up

- One bus at a time. Capture PT-CAN (500 kbit/s) first, which is the one this project needs. If a second pass on K-CAN (100 kbit/s) is wanted, move the two wires and restart with `--b1 100`.
- No on-board LED feedback guarantee: GPIO2 may not be an LED on every clone. The console status line (`can0=up rx=...`) is the indicator.
- No hardware protection on the CAN pins beyond what the transceiver module has. Connect ground first, and check that CAN-H and CAN-L are not touching 12 V before connecting.

## Shipping

A bare board in a padded envelope with the USB cable and a printed copy of the capture plan from the README is enough. Do not enclose the antenna area in foil. Label the CAN-H, CAN-L and ground leads clearly.
