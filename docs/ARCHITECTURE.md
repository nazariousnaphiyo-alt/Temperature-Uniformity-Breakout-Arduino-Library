# Architecture — Temperature Uniformity Breakout Module

## Product boundary
This is firmware for the standalone Temperature Uniformity Breakout Module V1.0.0, not a generic sensor expansion library. The board contains an Arduino Nano Every, CD74HC4067, nine onboard 10 kOhm NTC inputs, I2C OLED, three buttons, buzzer and microSD module.

The board-level pin map and physical NTC-to-multiplexer mapping are internal. Sketches select NTC1 through NTC9, assign roles/locations and set the NTC model.

## Fixed PCB map
| Function | Nano Every |
|---|---|
| MUX COM | A0 |
| MUX S0/S1/S2/S3 | D9/D8/D7/D6 |
| MUX enable | GND |
| SW1 OK / SW2 SET(-) / SW3 SET(+) | D3/D4/D5 |
| Buzzer | D2 |
| OLED SDA/SCL | A4/A5 |
| SD CS/MOSI/MISO/SCK | D10/D11/D12/D13 |

NTC1→I0, NTC2→I1, through NTC9→I8. The divider is +5 V → 10 kOhm resistor → ADC node → NTC → GND. Beta is not stated in the schematic and must be supplied from the actual NTC datasheet/calibration.

## Software layers
1. Board configuration — fixed MCU pins and NTC channel map.
2. CD74HC4067 driver — channel selection, settling and averaged ADC acquisition.
3. Sensor manager — configured NTC IDs, roles, labels, NTC parameters and readings.
4. Temperature engine — divider resistance, Beta equation and sensor fault classification.
5. Analysis engine — chamber statistics, per-sensor assessment and warm-up response.
6. Board services — OLED rendering, button debouncing and SD-card CSV logging.
7. Sketch interface — sensor selection, NTC parameters, target configuration and Serial Monitor output.

The analysis engine does not depend on OLED, buttons, SD or Serial. Board services consume analysis outputs.

## Analysis rules
- Chamber statistics include only valid chamber sensors.
- Ambient sensors are excluded.
- Invalid chamber readings are counted and excluded, never converted to zero.
- Each valid chamber sensor is checked against the configured target band independently.
- A warm-up test cannot declare stable while any configured chamber sensor is invalid.
- Every configured chamber sensor must remain within the target band continuously for the configured stability duration.
- Leaving the band or losing a chamber sensor resets the stability interval.
- Maximum overshoot is maximum chamber sensor temperature minus target, floored at zero.
- Stability spread is the full minimum-to-maximum temperature envelope observed during the stability interval.

## Standalone interaction
- OK cycles Overview → NTC1–5 → NTC6–9 → Settings.
- On Settings, OK starts/stops a warm-up test.
- SET(+) and SET(-) adjust target by 0.1 °C while idle.
- The sketch may set target and tolerance programmatically.
- A serial command parser is intentionally not part of V1.

## Logging
A running test logs to TEMPLOG.CSV at one-second intervals. It records elapsed milliseconds, target settings, sensor data, faults, per-sensor deviations/status, chamber statistics and warm-up results. No RTC is fitted, so the file records elapsed time rather than calendar timestamps.

## OLED implementation assumption
The current driver uses SSD1306Ascii with a 128x64 SSD1306-compatible display at I2C address 0x3C. The schematic confirms a four-pin I2C OLED connection but does not specify controller or address. This must be checked against the physical display before claiming full hardware validation.

## Verification boundary
CI compilation verifies that the example builds for Nano Every. It does not verify thermistor Beta, actual sensor mapping under heat, OLED controller/address, SD card behaviour, ADC calibration or thermal performance. Those require bench tests on the assembled PCB.
