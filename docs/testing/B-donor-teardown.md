# Phase B: Donor teardown checks (E70, no power)

> The donor is being stripped and has no power. These checks are continuity, resistance, photos and part numbers only. Do them **before** cutting any harness. See [README](README.md) for format.

## B-1 Photograph and label before removal

- **Goal:** never lose where a wire went.
- **Steps:**
  1. Photograph every connector in place, then unplugged (both faces), with a label in frame.
  2. Tag each harness branch at both ends (module name, connector, pin count).
  3. Record every module part number and software/hardware sticker (DDE, EGS / mechatronic, EKP, pedal, brake switch, VGSG, ATC700 actuator, GWS, alternator, glow plug module).
- **Pass:** every connector you will reuse has a photo, a tag, a pin count and a part number on record.
- **Record:** photo folder (local), a table in [results.md](results.md) with module, connector ID, pin count, part numbers. No VIN in anything committed.

## B-2 Harness pin tracing (DDE, EGS, pedal, brake switch)

- **Goal:** replace analogy pinouts in [subsystems/05](../subsystems/05-dde.md) and [07](../subsystems/07-egs-6hp28.md) with measured ones.
- **Needs:** DMM continuity / resistance mode, back-probe pins, the donor harness intact or as one piece.
- **Steps:**
  1. Ohm from each DDE connector pin to the far end of its wire (EGS plug, pedal plug, brake switch plug, fuse/relay positions, JBE, CAS, ground points). Record matches only.
  2. Identify the twisted PT-CAN pairs at DDE and EGS by tracing to each other.
  3. Identify the 15WUP wire (DDE, EGS, EKP share it; it used to come from the CAS).
  4. Same for the EGS plug: KL30G, grounds, 15WUP, PT-CAN, P/N, any LIN-type single wire to the GWS.
  5. Pedal: six wires to the DDE.
- **Pass:** every DDE and EGS pin that will be used has a confirmed far end (below 1 ohm end to end) and no unexpected continuity to its neighbours (above 1 Mohm).
- **Record:** measured pin tables; mark which analogy rows were right or wrong.

## B-3 CAN termination inside each module

- **Goal:** know which kept modules hold a terminator ([subsystems/01](../subsystems/01-two-bus-architecture.md)).
- **Steps:** with each module unplugged, ohm its PT-CAN H to L pins: DDE, EGS (at the plug), EKP, and for reference DSC and EMF.
- **Pass:** each module reads either about 120 ohm (terminator, 110-130 ohm) or high (no terminator, above 10 kohm). DSC and EMF expected to read about 120 ohm (BMW says they hold the terminators).
- **Record:** table. Decide where the two trunk terminators go.

## B-4 BMW brake light switch logic

- **Goal:** confirm which contact is normally open and which is normally closed ([subsystems/09](../subsystems/09-brake-pedal.md)).
- **Steps:** remove the switch; ohm every pin pair with the plunger released and pressed.
- **Pass:** one pair closed when released and open when pressed; another pair the opposite. Matches (or corrects) the House of Torque pin description (1 = 12 V, 2 = ground, 3 = test, 4 = brake light).
- **Record:** truth table.

## B-5 Accelerator pedal module

- **Steps:** with no power, ohm supply-to-ground and each track's resistance if it is potentiometric (likely Hall, so expect open or diode-like readings). Note the connector pin count and part number.
- **Pass:** pin count and part number recorded; powered test moves to C-10.

## B-6 A/C compressor

- **Goal:** clutched or clutchless, and what connectors ([subsystems/13](../subsystems/13-air-conditioning.md)).
- **Steps:** inspect the front of the compressor for a clutch plate and air gap; find every connector (clutch coil, control valve); ohm each.
- **Pass:** clutch present or not, clutch coil resistance (typically a few ohm), control valve coil resistance recorded; part number matches or differs from 64 52 9 185 146.
- **Record:** photos, resistances.

## B-7 Transfer case (ATC700) and VGSG

- **Goal:** settle the connector-count conflict (9/6/18 vs two 8-pin) and get motor data ([subsystems/04](../subsystems/04-4x4-and-atc700.md)).
- **Steps:**
  1. Count pins on every VGSG connector; photograph.
  2. Trace actuator wires from VGSG to the ATC700 motor: motor +/-, Hall supply/ground/signals, classification resistor.
  3. Ohm the motor winding, and the classification resistor.
- **Pass:** connector counts recorded; each actuator wire identified; motor winding resistance and classification resistor value recorded.
- **Record:** pin table, values.

## B-8 Remaining donor items to identify

- Glow plug control module connector and its DDE wires.
- Alternator BSD line and IBS (battery sensor) wires.
- Fan control wire(s) from the DDE.
- Oil pressure / oil level sensor wires.
- **Pass:** each traced to a DDE pin or a fuse/relay position, as in B-2.
