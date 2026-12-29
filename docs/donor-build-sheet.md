# Donor build sheet (2011 X5 xDrive35d, E70)

From a VIN decoder listing supplied by the owner (Dec 2026). The VIN is left out. The decoder is not affiliated with BMW, so confirm options against the car.

## Affects the swap

| Option | Why it matters |
|---|---|
| S322 Comfort access | In the 35d diagram, transmission plug X8532 pin 3 (BUS_PA) goes to X10134 on comfort-access cars, not straight to CAS. DDE X20001 pin 36 also goes to X10134. Check whether they are joined (inference, not verified). |
| S544 Cruise control with brake function | Missing cruise stalk (SZL) messages are linked to DDE fault 4C03. Keeping cruise means keeping the stalk and feeding its signal. |
| SA090 90 Ah AGM battery | The DDE talks to the battery sensor and alternator over BSD. Pull the sensor and cable with the alternator. |
| S4NB 4-zone automatic climate | Toyota A/C controls are being kept, so plan for the missing climate module (IHKA, DDE fault 4BF3). |
| S823 Hot-climate version | May include heavier cooling parts. Compare radiator and fan part numbers before leaving them behind. |

## Expected to stay with the X5

Unless a bench test shows the DDE or transmission needs one.

- Navigation, audio, DVD, phone, voice and TeleServices: S609, S615, S620, S639, S645, S655, S677, S697, S6AA, S6AB, S6FF, S6FL, S6UH, S6VC
- Cabin and body: S302, S316, S319, S328, S386, S402, S417, S430, S431, S441, S459, S464, S488, S493, S494, S496, S4AZ, S4NA, S4UB, S761
- Heating and ventilation: S248, S4NC
- Lights, visibility and parking aids: S3AH, S502, S508, S521, S522, S524, S563, S575, S8S4, S8TN
- Chassis and wheels: S212, S220 (self-levelling suspension), S245, S2C9, S2VB (tyre pressure display)
- Market and coding entries: S853 (English), S876 (315 MHz), S8KC, S8SL, S8SM, S8TL, S1CA

Missing standard equipment (cluster, stability control, fuel pump module and so on) is not on an option list. See the module files in [EDC17CP09-Swap-Library](https://github.com/th3cavalry/EDC17CP09-Swap-Library).

## Open item

The listing flags "check history" without giving a reason.
