# Library Architecture

## Product boundary

This library targets the standalone Temperature Uniformity Breakout Module V1.0.0. It is not a generic add-on for arbitrary external sensors. The board contains an Arduino Nano Every, one CD74HC4067, nine onboard 10 kOhm NTC inputs, an I2C OLED, three buttons, a buzzer and a microSD module.

The fixed PCB connections are defined once in src/TU_BoardConfig.h. Application sketches select NTC1 through NTC9; they do not pass mux pins or arbitrary mux channels.

## Fixed hardware map

| Function | Nano Every pin |
|---|---|
| MUX COM | A0 |
| MUX S0/S1/S2/S3 | D9/D8/D7/D6 |
| MUX enable | GND |
| OLED SDA/SCL | A4/A5 |
| SD CS/MOSI/MISO/SCK | D10/D11/D12/D13 |
| Buttons | D3/D4/D5 |
| Buzzer | D2 |

NTC1 maps to mux I0, NTC2 to I1, through NTC9 to I8. The board exposes nine thermistors although the multiplexer has sixteen channels.

The divider is VCC → 10 kOhm fixed resistor → ADC node → NTC → GND. The schematic specifies 10 kOhm NTC nominal resistance but does not specify Beta. Firmware must receive Beta from the component datasheet or calibration.

## Layers

- Board configuration: single source of truth for fixed pin and sensor-channel mapping.
- Sensor Manager: selected sensor IDs, roles, labels, thermistor model and latest readings.
- Multiplexer Driver: fixed CD74HC4067 address pins and analogue readout.
- Temperature Engine: averaged ADC acquisition, NTC conversion and fault reporting.
- Planned analysis: chamber statistics, uniformity/tolerance assessment and thermal response.
- Planned interface/storage: OLED, buttons and SD logger.
- Serial: sketch-level observation/debug output; a serial command parser is not required for V1.

## Public API direction

```cpp
TempUniformity module;
module.begin();
module.setNtcParameters(10000, actualBeta, 25, 10000, TU::NTC_TO_GND);
module.enableSensor(TU::NTC1, TU::SENSOR_CHAMBER, "Centre");
module.enableSensor(TU::NTC9, TU::SENSOR_AMBIENT, "Ambient");
module.setTargetTemperature(37.0, 0.5);
module.update();
```

## Engineering rules

1. Keep fixed PCB pin mapping internal and centralised.
2. Do not describe the board as supporting sixteen populated NTCs; it has nine.
3. Never invent the NTC Beta value.
4. Keep ambient readings out of chamber statistics by default.
5. Exclude invalid readings from statistics; never substitute zero.
6. Keep analysis independent of display, buttons, SD and Serial.
7. Do not mark features complete until compiled and tested on the Nano Every hardware.
