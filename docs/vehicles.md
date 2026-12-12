# Vehicles

## Donor: 2011 BMW X5 35d (E70)

- Engine: M57 (US M57D30T2)
- ECU: DDE7.3, Bosch EDC17CP09 (SW 1037550612, HW 0281017487 for the dump in use)
- Transmission: ZF 6HP28 with EGS
- Kept as a married set: DDE, engine, 6HP28 + EGS, transfer case (ATC700), CAS
- Already DPF/EGR deleted and tuned

## Chassis: 2016 Toyota Tacoma TRD Sport 4x4

- Original engine: 3.5L V6 2GR-FKS, 6-speed automatic
- About 139k miles as of November 2026
- Stock apart from a VF Tuner EROM v2 "Super Eco" tune
- Will be an off-road-only Baja / trophy sand dune race truck
- Toyota ECM and 2GR come out; the Tacoma CAN network stays

### Baseline before the swap

A review of about a dozen VF Tuner logs (Nov 8-25, 2026) found the engine healthy. Knock retard at 1,400-1,800 rpm under load matches the Super Eco shift schedule. Long-term fuel trims drift between -5% and -8% at heavy throttle. Bank 2 carries about 4-5% more fuel than bank 1 at low airflow, shrinking to about zero at high airflow. Intake and exhaust smoke tests passed and the offset appears to be normal part-to-part variation. Revisit if the gap exceeds 10%, total trims exceed +/-10%, or bank 2 codes appear (P0174, P11EB, P219B) or misfires.

This matters only if the 2GR is ever returned to service or sold.
