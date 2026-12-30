# Temperature Uniformity Breakout Arduino Library

Firmware library for the standalone Temperature Uniformity Breakout Module V1.0.0. The board uses an Arduino Nano Every, a CD74HC4067 analogue multiplexer and nine onboard 10 kOhm NTC thermistor inputs.

This is a board-specific library. The PCB fixes the Arduino and multiplexer connections. A sketch selects physical sensor identifiers NTC1 through NTC9; it does not assign Arduino pins or mux address pins.

## Hardware map

| Function | Nano Every connection |
|---|---|
| MUX COM | A0 |
| MUX S0, S1, S2, S3 | D9, D8, D7, D6 |
| MUX enable | GND (always enabled) |
| NTC1–NTC9 | MUX I0–I8 respectively |
| OLED | I2C A4/SDA, A5/SCL |
| SD card | SPI D10/CS, D11/MOSI, D12/MISO, D13/SCK |
| Buttons | D3, D4, D5 |
| Buzzer | D2 |

The multiplexer supports sixteen channels, but this PCB has nine NTC inputs.

## Development status

The board-specific fixed pin map and NTC selection/acquisition API are implemented in the 0.2.0 development line. Temperature statistics, uniformity/tolerance analysis, warm-up analysis, OLED/button operation and SD logging remain planned. This is not yet the completed 1.0.0 feature set.

## Basic usage

```cpp
#include <TempUniformity.h>
TempUniformity module;

void setup() {
  module.begin();

  // Beta below is illustrative only. Use the actual NTC datasheet value.
  module.setNtcParameters(10000.0f, 3950.0f, 25.0f, 10000.0f,
                          TU::NTC_TO_GND);

  module.enableSensor(TU::NTC1, TU::SENSOR_CHAMBER, "Centre");
  module.enableSensor(TU::NTC2, TU::SENSOR_CHAMBER, "Top Left");
  module.enableSensor(TU::NTC9, TU::SENSOR_AMBIENT, "Ambient");

  module.setTargetTemperature(37.0f, 0.5f);
}
```

The schematic identifies 10 kOhm NTCs and 10 kOhm fixed divider resistors, but does not specify the thermistor Beta value. Supply Beta from the actual component datasheet or calibration. The divider topology is VCC → 10 kOhm fixed resistor → measurement node → NTC → GND.

## API

- begin(): initialise fixed board connections.
- setNtcParameters(R0, beta, T0, Rseries, divider): configure the common NTC model.
- enableSensor(TU::NTC1 ... TU::NTC9, role, location): select an onboard input.
- disableSensor(sensorId): stop acquiring one selected input.
- setSampling(samples, settleMicroseconds): configure ADC averaging and mux settling.
- setTargetTemperature(targetC, toleranceC): configure the analysis target and band.
- update(): acquire all enabled sensors.
- getReading(sensorId, reading): retrieve a reading by physical sensor ID.
- getSensorConfig(sensorId, config): retrieve its role and location.
- Serial output is available through the sketch's normal Serial interface. V1 does not require a Serial command parser.

## Planned V1.0.0 stages

1. Chamber-only minimum, maximum, average and spread.
2. Per-sensor deviation from average and target, including individual tolerance status.
3. Ambient-to-target warm-up timing and stable-target confirmation.
4. OLED display and three-button standalone navigation/configuration.
5. SD-card logging of timestamped readings, settings, events and analysis results.
6. Integrated example and validation on the Nano Every hardware.

Core acquisition and analysis will remain independent of OLED, buttons, SD storage and Serial output.

## Hardware repository

[Temperature Uniformity Breakout Module — KiCad hardware design](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Module)

## Maintainer

Nazarious Naphiyo  
Biomedical Engineering | Hardware Design and Embedded Systems
