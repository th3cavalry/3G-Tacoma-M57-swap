# 12 Controller allocation

> **WIRING HAS NOT BEEN VERIFIED OR TESTED.** Rough baseline only. Bench test before use. Status words: see [README](README.md).

## Inventory

- 1 x Autosport Labs ESP32-CAN-X2 (gateway)
- 5 x Seeed XIAO ESP32-S3
- 1 x LilyGO T-Beam Supreme (ESP32-S3, LoRa, GPS)

## Allocation (`untested`)

| Controller | Job | Buses | Key I/O | Power |
|---|---|---|---|---|
| ESP32-CAN-X2 | Gateway: Toyota <-> BMW translation, "DSC" frames, Tacoma meter/VSC/A/C frames | CAN1 TWAI = Tacoma; CAN2 MCP2515 = BMW PT-CAN | none critical | 12 V on JST-PH (board rated 6-20 V nominal, 40 V max) |
| XIAO #1 | Shifter / GWS ([../shifter.md](../shifter.md)) | PT-CAN via SN65HVD230 | P/R/N/D, S/+/-, shift-lock MOSFET | KL15 via buck |
| XIAO #2 | Transfer case ([04](04-4x4-and-atc700.md)) | PT-CAN | BTS7960, current sense, 2 Hall, dial tap, 5 open-collector, 2 opto | KL30 + self-hold (for the post-ignition-off reference run) |
| XIAO #3 | Tacoma I/O: KL15/start sensing and optional start gate ([06](06-power-and-start.md)), brake monitor, A/C lock-sensor pulse and control valve PWM ([13](13-air-conditioning.md)) | Tacoma CAN listen, or none | optos, 2 small relays, 1 pulse output | Tacoma IG1/ACC via buck |
| XIAO #4 | Bench sniffer / injector, later spare | either | - | USB |
| XIAO #5 | Hot spare, pre-flashed with #1/#2 images | - | - | - |
| T-Beam Supreme | Logging, GPS speed reference, LoRa telemetry | none, or listen-only | GPS, SD | own battery/USB |

Notes:
- ESP32-CAN-X2: ESP32-S3 with native TWAI plus an MCP2515 on SPI, both with on-board transceivers. Put the busier receive bus (Tacoma) on TWAI; the MCP2515 has only two receive buffers, so give it the BMW trunk (`untested`).
- T-Beam stays out of the control path. Feed it from the gateway over one-way UART. No Wi-Fi/ESP-NOW on control nodes.

## XIAO power front-end (`untested`)

```
12 V (fused) --> reverse-polarity MOSFET --> TVS (SMBJ class) --> 12->5 V buck rated >= 36 V in
           --> Schottky --> XIAO 5V pad  (Seeed: 5V pin is VBUS; input only through a diode)
```

Inputs: 12 V signals through optos. CAN: SN65HVD230 (3.3 V). Avoid strapping pins GPIO0, GPIO3, GPIO45, GPIO46 for outputs that must hold a state at boot.

## Pin budgets

| Node | Needed | Fits on XIAO? |
|---|---|---|
| #1 shifter | 7 inputs, 2 CAN, 1 output | yes (see shifter.md; D2 unused) |
| #2 transfer case | dial ADC, current ADC, 2 Hall, 2 PWM, 2 EN, 2 CAN, 5 open-collector, 2 opto = about 17 | **no**, add an MCP23017 on I2C for the slow open-collector outputs |
| #3 Tacoma I/O | 3-4 opto inputs, 2 relay outputs, 1 pulse output, optional CAN | yes |

## Sources

- [Autosport Labs ESP32-CAN-X2 wiki](https://wiki.autosportlabs.com/ESP32-CAN-X2)
- [Seeed XIAO ESP32-S3 getting started](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
