# RIS Controller: PCB and Firmware

Control board and ESP32 firmware for a 1-bit Reconfigurable Intelligent Surface (RIS). The ESP32 steps through a codebook of ON/OFF switch patterns, reads the received SNR from LabVIEW over USB serial, and locks the pattern with the highest SNR.

Design is based on the control-circuit architecture in:
R. Wang, Y. Yang, B. Makki, A. Shamim, "A Wideband Reconfigurable Intelligent Surface for 5G Millimeter-Wave Applications," *IEEE Trans. Antennas Propag.*, vol. 72, no. 3, pp. 2399-2410, Mar. 2024. doi:10.1109/TAP.2024.3352828

## Scope

| Item | This repo | Reference paper |
|---|---|---|
| Array size | **8x8 (64 switches)** | 20x20 (400 switches) |
| Shift registers | 8x 74HC595, daisy-chained | 50x 74HC595 |
| Switch drive | IRLML2244TRPbF PMOS (SOT-23) + LED per channel | pMOS + LED per channel |
| MCU | ESP32 | ESP-WROOM-32 |

Scaling to 20x20 is **not** implemented.

## Design Overview

![Schematic, root sheet](docs/images/schematic_root_sheet1.png)
*Root schematic (sheet 1/6): 74HC595 driving 8 PMOS channels, each with a series resistor and LED. Sub-sheets repeat this block for the daisy-chained registers (SD0 -> SD1 -> SD2 ...).*

![Schematic, sub-sheet](docs/images/schematic_group1_sheet2.png)
*Sub-sheet (2/6): second and third 74HC595 stages, chained through the Q7' serial-out pin.*

![PCB layout](docs/images/pcb_layout.png)
*KiCad PCB editor view: 2-layer layout with one 74HC595 + 8 PMOS/LED channels per column.*

![3D top view](docs/images/pcb_3d_top.png)
![3D bottom view](docs/images/pcb_3d_bottom.png)
*3D renders: top (PMOS, resistors, shift registers, 8-pin output headers) and bottom (LEDs, 5-pin input connector: CLOCK, LATCH, VCC, GND, DATA).*

## Hardware

- 2-layer FR4, 271.55 x 110.05 mm, 1.69 mm thickness (from the Gerber job file)
- Fabrication outputs: `hardware/gerbers/` (Gerbers + drill + drill map, KiCad export)
- Ordering: upload the contents of `hardware/gerbers/` zipped to your fab house

## Firmware

`firmware/ris_controller/ris_controller.ino`

- Libraries: `LiquidCrystal_I2C`, `Wire`
- Pins: DATA = GPIO23, CLOCK = GPIO18, LATCH = GPIO5; LCD I2C address 0x27
- Serial: 115200 baud, one SNR value per line terminated with `\n`
- Flow: wait for SNR -> scan `NUM_PHASES` patterns (80 ms settle, one SNR read per pattern) -> lock best pattern

## Known limitations

- Firmware shifts out 2 bytes (16 bits) per pattern; the PCB chain is 8 bytes (64 bits)
- `readOneSNR()` blocks forever if no data arrives (no timeout)
- Uses software `shiftOut()`

## Repository layout

```
hardware/gerbers/        Gerber, drill, job files
firmware/ris_controller/ ESP32 Arduino sketch
docs/images/             Schematic, layout and 3D render screenshots
```

## License

Firmware: MIT. Hardware: choose and state a license (e.g. CERN-OHL-P).
