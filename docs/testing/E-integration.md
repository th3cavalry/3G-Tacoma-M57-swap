# Phase E: Integration in the truck (after the swap)

> Only after A-D have passed. Go step by step; stop at the first failure. Truck on stands or chocked for E-1 to E-4. See [README](README.md).

## E-1 Static checks, power off

- **Pass:** BMW PT-CAN reads 60 ohm (54-66); Tacoma bus reads 54-69 ohm; every new circuit fused; ground straps engine-frame-body below 0.05 ohm; no continuity from any CAN line to ground or 12 V.

## E-2 First power-up (engine disabled)

- **Steps:** disable injection or fuel; battery on; Tacoma IG on through the kill switch.
- **Pass:** BMW KL15 / 15WUP relay pulls in only with the kill switch on and a valid fob; DDE, EGS, gateway and nodes all on their buses with no error frames; Tacoma meter shows no unexpected lamps beyond those accepted in D-4; DDE after-run completes after IG off.

## E-3 Start interlock

- **Steps:** starter enabled, fuel still disabled. Try to crank in P, R, N, D (EGS P/N wire and range switch both involved), with and without brake, with the kill switch off.
- **Pass:** cranks only in P or N with brake pressed and kill switch on; 0 of 5 attempts crank in R or D or with the kill switch off; starter drops out on button release or timeout.

## E-4 First start

- **Steps:** enable fuel; start; idle 5 minutes; watch DDE live data and faults; Tacoma tach and coolant.
- **Pass:** starts within 5 s of cranking; STAR (or the XIAO #3 start gate) drops out at about 500 rpm; tach matches DDE RPM within 2 %; coolant gauge rises sensibly; no new active DDE faults beyond the masked list.

## E-5 Shifting, stationary

- **Steps:** engine running, brake held, wheels off the ground or vehicle secured; select R, N, D, S, + / -, P.
- **Pass:** transmission engages each range (feel and EGS-reported gear) within 1 s; leaves P only with brake; Tacoma meter PRND matches; no active EGS faults except an accepted LIN fault.

## E-6 Low-speed drive

- **Steps:** empty lot; 0-20 mph, stop, reverse; repeat 10 times.
- **Pass:** speedometer matches GPS (T-Beam) within 3 %; EGS upshifts and downshifts with no limp; ABS works on a hard stop; VSC/TRAC lamp off; no new faults.

## E-7 4WD

- **Steps:** 2H -> 4H while rolling below 20 mph; stop, N, 4H -> 4L; drive; back to 2H.
- **Pass:** A.D.D. engages; ATC700 mode follows the dial; meter 4WD / 4LO lamps correct; no P17AC or other 4WD faults.

## E-8 A/C

- **Pass:** compressor engages on demand and stays on for 15 minutes at idle and driving; evaporator temperature (0x354) drops below 10 C; DDE veto works (simulate by forcing the permit relay off); no B1422.

## E-9 Fault injection on the road (closed area, low speed)

- **Steps:** at a walking pace in an empty lot: briefly unplug the gateway; then the shifter node.
- **Pass:** truck behaves safely (transmission goes to a defined fallback, engine keeps running or shuts down cleanly, shift lock stays safe); recovers on reconnect; behaviour recorded.

## E-10 Heat soak and endurance

- **Steps:** 30 minutes of hard off-road-style use, then idle 10 minutes and shut down; restart hot.
- **Pass:** node enclosures below 70 C; no CAN error frames; hot restart within 5 s; no new faults.
