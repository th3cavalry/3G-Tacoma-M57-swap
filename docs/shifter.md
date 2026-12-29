# Shifter: Toyota lever to BMW 6HP28 (rough draft)

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.**
> This is a hypothetical baseline that sets out the layout of the shifter setup for controlling the 6HP28. Every pin number, circuit value and signal level below must be bench-checked before anything is powered or connected to the 6HP28 controller. Treat the whole page as `untested`.

Status words follow the [README](../README.md#conventions): `listed` (stated in a published source), `analogy` (from a different chassis or model), `untested` (our inference). One more is used on this page: `unconfirmed` means it came from a secondary or AI-generated source, or sources disagree. Do not wire from anything marked `unconfirmed`.

Related: [how-it-works](how-it-works.md) section 2 (E70 selector and the 6HP28), [modules](modules.md), [todo](todo.md).

## 1. Goal and scope

- Keep the 2016 Tacoma floor shifter and its cable.
- **Keep the Toyota transmission range switch** (park/neutral position switch, OEM 84540-60050) and drive it from the shifter cable, remote-mounted, because the 2016 floor shifter itself does not appear to report P/R/N/D (see section 3 and open question 1).
- A Seeed **XIAO ESP32-S3** reads the range switch and the shifter's S / + / - switches and plays the BMW gear selector (GWS) toward the 6HP28 controller on the BMW PT-CAN trunk.
- The EGS keeps enforcing its own brake and park interlocks. The ESP32 reports driver intent and does not invent interlock logic (see how-it-works section 2).

Not covered yet: frame IDs and byte layouts, LIN, the transfer-case dial (separate ESP32), the cluster gear display (gateway job, see todo).

## 2. Layout (hypothetical)

```
  Toyota floor shifter                         Remote bracket (under floor / tunnel)
  --------------------                         -------------------------------------
  lever -- shift cable --------------------->  Toyota range switch 84540-60050
  S / + / - switches (T23)                       P, R, N, D outputs (12 V when selected)
  shift-lock solenoid                                  |
        |                                              |
        | S, SFTU, SFTD, solenoid                      | P, R, N, D
        v                                              v
  +-----------------------------------------------------------------+
  |  input conditioning (opto / dry-contact)   output driver (MOSFET) |
  |                    XIAO ESP32-S3                                  |
  |                         |  TWAI TX/RX                             |
  |                    CAN transceiver                                |
  +-------------------------|---------------------------------------+
                            |
                  BMW PT-CAN trunk  ---  6HP28 controller (GS19D), DDE, CAS, gateway
```

The 6HP28 does not use the shift cable. Park is applied electrically by the transmission, so the cable only moves the range switch. The lever is a selector and nothing else.

## 3. Toyota-side signals

### 3.1 Transmission range switch (P1), what we plan to retain

| Item | Detail | Status |
|---|---|---|
| Part | 84540-60050, supersedes 84540-04020 | `listed` (Tacoma3G thread) |
| Location | Outside the transmission, passenger side; moves with the manual shaft via the cable | `listed` (forum, service-manual quotes) |
| Pin 2 (RB) to pin 6 (PL) | Continuity with lever in P | `listed` (2016 service data) |
| Pin 2 (RB) to pin 1 (RL) | Continuity with lever in R | `listed` (2016 service data) |
| N and D output pins | Not confirmed. Two secondary sources suggest pin 3 for N and pin 7 for D, but they disagreed with the service data on the other pins | `unconfirmed` |
| Starter-inhibit contacts (B, L) | Separate circuit, closed in P and N. Suggested pins 4 and 5. Not needed with the BMW start path; leave unconnected and insulated | `unconfirmed` |
| Behaviour | RB is a common feed switched out to one of P/R/N/D. At the ECM, the active position reads 11-14 V and the others read below 1 V. D is also high in S, "+" and "-" | `listed` (service manual, ECM terminals, 2GR-FKS) |
| Validity rule Toyota uses | Two or more of P/R/N/D active, or none, is treated as a switch fault | `analogy` (other Toyota repair manuals) |

ECM-side terminals, for reference when tracing the harness (2GR-FKS): P E12-18, R E12-17, N E12-28, D E12-27, NSW E13-13. The ECM is removed in this build, so these are only useful for finding the wires.

### 3.2 Shifter transmission control switch (T23), the S / + / - switches

| Pin | Name | Meaning | Status |
|---|---|---|---|
| 1 | SFTD | To E (ground) while lever held at "-" | `listed` |
| 2 | E | Ground | `listed` |
| 3 | SFTU | To E (ground) while lever held at "+" | `listed` |
| 4 | IG | Ignition supply, 11-14 V with ignition on | `listed` |
| 5 | S | Connected to IG while lever is in S, "+" or "-" | `listed` |

- Resistance checks in the manual are under 1 ohm when active and 10 kohm or more otherwise, so these look like plain contact switches, not Hall sensors. `listed`
- Source is the 2015-2018 Tacoma manual chapter for the 2TR-FE. We assume the 2GR-FKS truck uses the same shifter switch. `unconfirmed`
- ECM-side terminals (2GR-FKS): S E13-32, SFTU E13-8, SFTD E13-7. Those inputs sit at about 12 V in S and drop below 1 V when "+" or "-" is held. `listed`
- Some secondary sources describe a 12-pin T23 with the shift lock ECU, park switch and ACC all built in. That conflicts with the 5-pin switch above and is **not** used here. `unconfirmed`

### 3.3 Shift lock (solenoid), key interlock

- The lever has a shift-lock solenoid and a cover-hidden override button. `listed`
- On older trucks a separate shift-lock control ECU energizes the solenoid when the stop-lamp switch is on and the lever is in P. Whether the 2016 truck has the same arrangement or an integrated unit is `unconfirmed`.
- The truck has the Toyota smart key (push-button start). The Park-confirm path to the Toyota key system is `unconfirmed` for the 2016. Keeping the factory range-switch harness plugged in preserves whatever the original wiring did with P, but which Toyota modules still need it with the ECM gone is open.

## 4. XIAO ESP32-S3 pin plan (proposed, `untested`)

Pin map taken from the Seeed XIAO ESP32-S3 wiki. GPIO0 (boot), GPIO3 (JTAG source), GPIO45 and GPIO46 are strapping pins; **D2 (GPIO3) is left unused for that reason**. The XIAO has no CAN transceiver, so an external 3.3 V one is needed.

| XIAO pin | GPIO | Use | Direction |
|---|---|---|---|
| D0 | 1 | Range switch P | in |
| D1 | 2 | Range switch R | in |
| D2 | 3 | **Unused** (strapping pin) | - |
| D3 | 4 | Range switch N | in |
| D4 | 5 | Range switch D | in |
| D5 | 6 | Shifter S (S / + / - gate) | in |
| D6 | 43 | CAN TX to transceiver | out |
| D7 | 44 | CAN RX from transceiver | in |
| D8 | 7 | Shifter SFTU ("+") | in |
| D9 | 8 | Shifter SFTD ("-") | in |
| D10 | 9 | Shift-lock solenoid driver gate | out |
| (onboard) | 21 | Status LED (active low) | out |

Notes:
- GPIO43/44 are the default UART pins. This plan relies on native USB for the serial console. TWAI can be routed to other GPIOs if that turns out to be a problem.
- Brake state for the solenoid comes over CAN (0x0A8 carries brake status in our notes, `dbc`, unconfirmed on E70) because no pin is left. A hardwired brake input would need a pin from this table or a pin expander.
- No pin is allocated for LIN. If the EGS needs the LIN path as well as PT-CAN (open question 3), the plan needs a second UART, a LIN transceiver and a rethink of this table.

## 5. Input conditioning (illustrative values, not calculated or checked)

**12 V signals** (range switch P/R/N/D outputs, and S if IG is fed 12 V): use one optocoupler per channel. Do not connect these straight to a GPIO.

```
 12 V signal --[ ~4.7k ]--> opto LED --> GND      (1N4148 reverse-parallel across the LED)
 opto transistor: emitter to GND, collector to GPIO with pull-up to 3V3
 GPIO reads LOW when the position is selected (inverted in firmware)
```

- A plain resistor divider is a possible alternative, but 33k/10k only gives about 2.8 V at 12 V, which is close to the logic-high threshold. Check the ESP32-S3 datasheet before using one.
- Automotive supply spikes are not handled by this sketch. A TVS on the 12 V feed and a series resistor are the minimum to add.
- High-impedance taps in parallel with the factory harness, so the existing loads on these wires keep working. (Whether any still exist is open.)

**Dry contacts** (SFTU, SFTD): contact to E, so use the GPIO internal pull-up plus an external 10k to 3V3, a small series resistor, and a small capacitor to ground for debounce and ESD. E goes to the board ground.

**S in dry-contact mode:** only if T23 is purely passive, the IG pin could be fed from the board's 3V3 instead of 12 V. Measure first. If the shifter has any electronics tied to IG, this would be wrong.

## 6. Outputs

**CAN to the 6HP28:** the ESP32 acts as a node on the BMW PT-CAN trunk (500 kbps, unverified for this car). It is a stub node, not a bus end, so it gets no termination of its own. Keep the stub short. Frame IDs, byte layouts, counters and CRC rules are not captured yet (see todo). Candidate IDs from how-it-works: 0x192 and 0x198 (GWS), 0x1D2 (EGS display); `analogy`, unconfirmed on E70.

**Shift-lock solenoid:** low-side MOSFET with a flyback diode, gate on D10. Hypothetical rule: energize only when the brake is pressed and the range switch shows P, so the lever behaves like the factory one. Failure mode to think about: if the ESP32 or its CAN brake input is dead, the lever is held in P until the mechanical override button is used. Whether to drive the solenoid directly or keep a Toyota shift-lock unit depends on what the real connector turns out to be (section 3.3).

## 7. Firmware logic (sketch, `untested`)

1. Read P, R, N, D, S, SFTU, SFTD. Debounce (illustrative: 20-30 ms).
2. Range validity: exactly one of P/R/N/D active. None active is normal during travel between detents, because the wiper may break contact; hold the last valid range for a short window (illustrative: 150 ms) and then flag invalid. More than one active is a fault.
3. S mode: S active means sequential mode. D is also active in S, "+" and "-", so S takes priority over D. "+" and "-" are momentary taps.
4. Build the GWS "lever operation" frame from the above, with the right counter and CRC (rules to capture from a real selector or the EGS).
5. Listen to the EGS gearbox-data frames to learn the engaged range. Compare with the requested range and use the status LED to show a mismatch or invalid input.
6. Brake interlock, park conditions, speed limits: left to the EGS.
7. Behaviour when inputs are invalid or the lever is between ranges, and what the EGS does when the GWS goes silent, are open (bench).

Mapping (all `untested`):

| Toyota input | Intended BMW selector meaning |
|---|---|
| P | Park request (the E70 lever has a Park button; how it maps to the frame is TBD) |
| R | Reverse |
| N | Neutral |
| D (and not S) | Drive |
| S | Manual/sequential mode (frame detail TBD) |
| "+" / "-" tap in S | Up/down shift request (frame detail TBD) |

## 8. Mechanical (range switch mounting)

- The factory switch mounts on the transmission's manual shaft, and the cable end lever moves it. A bracket has to reproduce the shaft interface and the lever geometry. Measure the cable travel and the arc at the transmission end before designing anything.
- Detents: the "feel" of the lever positions may come from the console shifter, from the transmission, or from the switch. Not known. If the switch has no detent of its own, the lever stopping positions have to line up with the switch positions through the bracket and cable adjustment.
- Cable installs with the switch in Neutral (there is a line on the switch). `listed` (forum, older trucks).
- A Toyota TSB warns that rotating the manual shift lever before the park/neutral switch is installed can detach the detent spring. That is about the transmission side and does not apply to a bracket, but check before reusing any parts. `listed` (TSB T-SB-0049-11).
- Fallback if the bracket approach does not work: add Hall sensors or microswitches at the shifter, or a rotary position sensor on the cable.

## 9. Power

- Switched 12 V (fused) to an automotive-rated buck converter, 5 V out. Which 12 V source (Tacoma IG, CAS KL15, KL15 wake-up) is TBD and depends on when the EGS expects the GWS to be awake.
- Seeed's wiki says the XIAO 5V pin is the USB VBUS output and may be used as an input only through a diode. Plan for a Schottky diode in series and check Seeed's schematic.
- Reverse-polarity and load-dump protection are not designed yet.

## 10. Open questions

1. The console and the dash both light PRNDL positions on the real truck. Does the shifter have its own position output, or are both lit from the transmission switch? Test: with ignition on, unplug the range switch. If both go dark, the shifter has no P/R/N/D sensing of its own.
2. Real T23 and shift-lock connector pin counts and layout on the 2016 shifter (5-pin vs 12-pin descriptions disagree).
3. Does the 6HP28 EGS accept the selector over PT-CAN alone, or does it also need LIN? The 35d diagram wires selector LIN to transmission pin 8 ([e70-35d-wiring.md](e70-35d-wiring.md)); whether it is required is still a bench question.
4. What the EGS does if the GWS frames stop, or report an invalid selection.
5. N and D pin numbers on P1, and any overlap between positions as the wiper moves.
6. Which Toyota modules (smart key, reverse lamps, cluster, A/C) still use P/R/N/D, now that the ECM is gone.
7. How the BMW Park button should be represented for a lever that is in P by position.

## 11. Bench checklist (do in order; nothing here is done)

- [ ] Photograph and label every connector on the shifter. Count pins. Record part numbers.
- [ ] Shifter, unpowered: ohm each pin against lever position, including S, "+" and "-". Write the real pin map from the readings, not from this page.
- [ ] Shifter powered through a current-limited supply: measure open-circuit voltage on every pin before connecting the ESP32.
- [ ] Range switch on the bench: ohm RB to each output pin through P, R, N, D. Record N and D pins, and the angle window of each position, and any overlap or gap.
- [ ] Run the unplug test from open question 1 on the truck, if it is still intact.
- [ ] Build the input conditioning on a breadboard. Confirm the ESP32 reads each position correctly and prints state over USB. No CAN yet.
- [ ] Add the CAN transceiver and check the bus with a second node. Then capture the real selector and EGS frames.
- [ ] Only then connect to the 6HP28 controller. Record every EGS complaint.
- [ ] Solenoid driver last, on the bench with the shifter out of the truck.

## 12. Sources

- 2015-2018 Tacoma service manual mirror: [ECM terminals (2GR-FKS)](https://www.ttguide.net/terminals_of_ecm-947.html), [transmission control switch circuit](https://www.ttguide.net/transmission_control_switch_circuit-1022.html)
- 2016 Tacoma service data (park/neutral switch rows): [jdmfsm.info](https://jdmfsm.info/Auto/Japan/Toyota/Tacoma/N300%20Tacoma%20(2015-2023)/2016%20Tacoma%20Service%20Manual%20USDM/01%20General,%20Maintenance,%20Specifications%20&%20Tools.pdf)
- [Tacoma3G park/neutral switch thread](https://tacoma3g.com/threads/park-neutral-position-switch.14203) (part numbers)
- [Shift lock release guide](https://www.paulstravelpictures.com/2016-2021-Toyota-Tacoma-Transmission-Shift-Lock-Release-Guide)
- [Seeed XIAO ESP32-S3 pin map](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- Two AI-generated pin tables were reviewed and rejected where they conflicted with the manual. They are the source of the `unconfirmed` items.
