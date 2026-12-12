# Listen-only CAN sniffer (for logging a donor E70)

A small logger for the Autosport Labs ESP32-CAN-X2 so someone with a running E70 X5 35d can record its CAN traffic and send the log back. It listens only: the firmware never transmits, and the MCP2515 side runs in listen-only mode so it does not even acknowledge frames. It cannot talk to, or change anything in, the car.

**Status: not tested on hardware.** The firmware was written against the same pin map and libraries as the ESP32-S3-CANBUS-Gateway project and only syntax-checked on a PC against stub headers; the logger script was tested on sample data only. Flash it and run the bench test below before sending the board anywhere.

## What you need

- One ESP32-CAN-X2 (this is the second board if the gateway uses the first), a USB-C data cable, and a laptop with Python 3 and `pip install pyserial` (any OS).
- Three thin wires or back-probe pins with leads for CAN-H, CAN-L and ground. A breakout for the connector you tap is better than piercing wires.
- Optional: 12 V power for the board from the car through a 1 A fuse. Powering from the laptop's USB is simpler and gives a common ground only through the CAN ground wire, so connect the ground lead first.

## Before the board leaves the bench

1. In `tools/can-sniffer`, run `pio run -t upload` (PlatformIO). If the serial monitor stays silent, change `ARDUINO_USB_CDC_ON_BOOT` to 0 in `platformio.ini`.
2. Run `python3 sniff_log.py`. You should see `# sniffer v1 listen-only` and a status line every two seconds.
3. Test on a running car with a known bus. Any OBD-II port has CAN-H on pin 6 and CAN-L on pin 14 and ground on pins 4 and 5. On the Tacoma, run `python3 sniff_log.py --scan1` with the key on; it should report 500 kbit/s. This is also the first of the pre-2GR logging runs in [todo](../../docs/todo.md).
4. Check that the lines look like `(12.345678) can0 1A0#...` in the log file and that the frame counts climb.
5. **Termination:** the X2 ships with a 120 ohm termination jumper per channel. Both must be removed or cut before tapping a live bus. A tap that adds a third 120 ohm load can disturb a 60 ohm network. The vendor's wiki describes the jumpers; the gateway's pin note calls them TERM1 and TERM2.

## Finding the bus on the E70

The E70 has several buses. The two that matter here:
- PT-CAN at 500 kbit/s: carries the DDE, DSC, the transmission controller and the transfer-case controller. This is the one we need.
- K-CAN at 100 kbit/s: CAS, cluster, climate and body modules.

On E9x cars a forum thread reports the OBD-II pins 6 and 14 wired to K-CAN through the junction box; the E70 may differ, so treat that as unconfirmed. The scan command tells you which bus you are on: 500 kbit/s traffic with frame IDs such as 0x0A8, 0x0AA, 0x1D0 is PT-CAN; 100 kbit/s traffic with 0x130 or 0x1B4 is likely K-CAN. If the OBD port only shows K-CAN or diagnostic traffic, PT-CAN has to be tapped at a module connector (DSC, DDE or the transfer-case control unit under the left luggage floor next to the battery). Use a wiring diagram for the exact pins and confirm by measuring about 60 ohm across the pair with the car off before connecting.

Safety:
- Keep the board's own power wires fused and away from airbag wiring (yellow). Do not pierce wire insulation; use back-probes or a breakout.
- Connect ground first. Check that CAN-H and CAN-L are not touching 12 V before connecting.
- The sniffer does not need the engine running, but the buses are asleep with the car locked and off; wake them with the key.

## Recording

```
python3 sniff_log.py --scan1          # first time: find the bit rate on can0
python3 sniff_log.py                  # normal run: can0 500k, can1 100k
```

The script writes `can_log_<date>.log` (open it in SavvyCAN, format candump) and `can_log_<date>.log.notes.txt`. While it records, type a note and press Enter at each step below; the note is stamped with the time of the last frame. The BOOT button also drops a numbered marker line.

The VIN frame (0x380) is blanked in the log by default. Check the logger's `--keep-vin` option only if you want it kept. Logs are never to be committed to this repo (`logs/` and `captures/` are ignored).

## Capture plan (about 20 minutes)

Type each line as a note when you do it. Do each step for a few seconds and keep the log running.

1. Car locked and asleep, then unlock with the fob (central locking).
2. Key in / start-stop pressed **without** the brake: ignition stage 1, stage 2, then off. This shows the terminal status frames.
3. Brake pressed, start. Engine running at idle for 30 seconds.
4. Selector: P to R, to N, to D, back to N, to P. Pause a few seconds in each. Then M/S gate: + and - taps in manual mode.
5. Brake pedal pressed and released; accelerator pedal blips (stationary) from idle to about 50 percent and to full.
6. Cruise stalk operations if fitted (set, resume, cancel).
7. DSC off button pressed and released; steering wheel left and right lock to lock.
8. Headlights, A/C on and off, rear defrost.
9. If safe and legal: drive slowly in a straight line, accelerate to 30 km/h and brake, to capture wheel and vehicle speed frames.
10. Engine off, key out, door open and closed, then leave the log running for two minutes while the car goes to sleep.

## Sending the log back

Send the `.log` and `.notes.txt` files. They contain no VIN unless `--keep-vin` was used, but the car owner should still decide whether to share them.

## Commands (serial)

`b1 <kbps>`, `b2 <kbps>`, `scan1`, `scan2`, `stats`, `mark`. Defaults: can0 (TWAI) 500 kbit/s, can1 (MCP2515) 100 kbit/s. The PT-CAN wires go on CAN1 (the 500 kbit/s channel) because the MCP2515's two receive buffers can overrun at that rate.

## Known limits

- Not run on hardware yet. Possible compile issues: the `Serial.setTxTimeoutMs` call (needs a recent Arduino-ESP32 core) and the MCP2515 library's API names.
- USB streaming needs a laptop. A battery-only logger with an SD card would need extra hardware and a free-pin check on the X2 headers.
- A listen-only node cannot trigger replies. If a message is only sent in response to a request, it will not appear.
