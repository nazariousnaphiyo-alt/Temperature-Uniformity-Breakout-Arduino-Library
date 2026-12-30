# Temperature Uniformity Breakout Arduino Library

An Arduino library for multi-point temperature acquisition using the **Temperature Uniformity Breakout Module**. The library is being developed to measure temperature at multiple physical locations, preserve each sensor's location identity, and provide the measurement foundation for temperature-uniformity and thermal-response analysis.

The software is designed for reusable thermal measurement applications such as incubators, environmental chambers, ovens, heating enclosures and temperature-controlled storage.

> **Development status:** Initial sensor-management and temperature-acquisition architecture is committed. This is an early development release (0.1.0), not the completed Version 1.0.0 feature set. Statistics, tolerance assessment, thermal response analysis, OLED/button interaction, SD logging and serial command handling remain future implementation stages.

## Hardware interface

The initial acquisition layer targets the module's **CD74HC4067 16-channel analogue multiplexer** and 10 kΩ NTC thermistor inputs.

- Up to 16 multiplexer channels can be registered.
- Each registered sensor has a chamber or ambient role.
- Each sensor has a location label.
- NTC nominal resistance, Beta value, nominal temperature, fixed divider resistance and divider orientation are configurable.
- ADC resolution is configurable when the multiplexer interface is initialised.

The current hardware schematic uses 10 kΩ NTC thermistors and 10 kΩ divider resistors. The exact Beta value must be taken from the actual thermistor datasheet or established through calibration; it is deliberately not treated as a universal 10 kΩ NTC property.

## Current implementation

| Component | Current state |
|---|---|
| Sensor registration and configurable sensor count | Implemented |
| Chamber and ambient sensor roles | Implemented |
| Location labels | Implemented |
| CD74HC4067 channel selection | Implemented |
| Averaged ADC acquisition | Implemented |
| Configurable NTC Beta and divider conversion | Implemented |
| Open/short rail fault indication | Implemented |
| Min/max/average and temperature spread | Planned |
| Deviation and tolerance assessment | Planned |
| Ambient-to-target thermal response analysis | Planned |
| OLED and physical-button interface | Planned |
| SD-card data logging | Planned |
| Optional Serial Monitor command interface | Planned |

## Repository structure

```text
Temperature-Uniformity-Breakout-Arduino-Library/
├── src/
│   ├── TempUniformity.h
│   ├── TempUniformity.cpp
│   ├── TU_Types.h
│   ├── TU_AnalogMux4067.h
│   ├── TU_AnalogMux4067.cpp
│   ├── TU_SensorManager.h
│   ├── TU_SensorManager.cpp
│   ├── TU_TemperatureEngine.h
│   └── TU_TemperatureEngine.cpp
├── examples/
│   └── BasicSensorRead/
│       └── BasicSensorRead.ino
├── docs/
│   └── ARCHITECTURE.md
├── library.properties
├── keywords.txt
└── README.md
```

## Installation

### Arduino IDE

1. Download the repository as a ZIP file from GitHub.
2. In Arduino IDE, select **Sketch → Include Library → Add .ZIP Library**.
3. Select the downloaded ZIP.
4. Open **File → Examples → TemperatureUniformity → BasicSensorRead**.

Alternatively, clone the repository and copy the library folder into your Arduino sketchbook's `libraries` directory.

## Basic usage

The following example shows the current API shape. Pin assignments, multiplexer channels, divider orientation and NTC Beta value must be adjusted to match the actual board wiring and thermistor datasheet.

```cpp
#include <TempUniformity.h>

const uint8_t MUX_SIG = A0;
const uint8_t MUX_S0 = 2;
const uint8_t MUX_S1 = 3;
const uint8_t MUX_S2 = 4;
const uint8_t MUX_S3 = 5;

const float NTC_R0 = 10000.0f;
const float NTC_BETA = 3950.0f; // Example only: replace with the actual NTC value.
const float NTC_T0_C = 25.0f;
const float DIVIDER_R = 10000.0f;

TempUniformity module;

void setup() {
  Serial.begin(115200);

  if (!module.begin(MUX_SIG, MUX_S0, MUX_S1, MUX_S2, MUX_S3)) {
    Serial.println("Multiplexer initialisation failed");
    while (true) {}
  }

  module.addSensor(0, TU::SENSOR_CHAMBER, "Centre",
                   NTC_R0, NTC_BETA, NTC_T0_C, DIVIDER_R,
                   TU::NTC_TO_GND);

  module.addSensor(1, TU::SENSOR_CHAMBER, "Top Left",
                   NTC_R0, NTC_BETA, NTC_T0_C, DIVIDER_R,
                   TU::NTC_TO_GND);

  module.addSensor(8, TU::SENSOR_AMBIENT, "Room",
                   NTC_R0, NTC_BETA, NTC_T0_C, DIVIDER_R,
                   TU::NTC_TO_GND);
}

void loop() {
  const bool allValid = module.update();

  for (uint8_t i = 0; i < module.sensorCount(); ++i) {
    TU::SensorConfig config;
    TU::SensorReading reading;

    if (module.getSensorConfig(i, config) &&
        module.getReading(i, reading)) {
      Serial.print(config.location);
      Serial.print(": ");

      if (reading.valid) {
        Serial.print(reading.temperatureC, 2);
        Serial.println(" C");
      } else {
        Serial.print("Sensor fault, status ");
        Serial.println((uint8_t)reading.status);
      }
    }
  }

  (void)allValid;
  delay(1000);
}
```

### API notes

- `begin(signalPin, s0, s1, s2, s3, adcMax)` configures the CD74HC4067 interface. The default ADC maximum is 1023.
- `addSensor(channel, role, location, R0, beta, T0, Rseries, divider)` registers a sensor.
- `setSampling(samples, settleMicroseconds)` configures averaging and mux settling delay.
- `update()` acquires all registered sensors and returns `true` only when every configured sensor produces a valid reading.
- `sensorCount()` returns the number of registered sensors.
- `getSensorConfig(index, config)` returns the sensor's role and location/configuration.
- `getReading(index, reading)` returns its latest raw ADC value, temperature and status.

The divider orientation must match the circuit:

- `TU::NTC_TO_GND`: VCC → fixed resistor → ADC node → NTC → GND.
- `TU::NTC_TO_VCC`: VCC → NTC → ADC node → fixed resistor → GND.

A rail reading is reported as an open- or short-circuit fault according to the selected divider orientation. This is a basic diagnostic; wiring faults and analogue noise should still be checked during hardware testing.

## Architecture

The library is being developed as independent layers:

1. **Sensor Manager** — stores registered sensors, roles, labels and NTC parameters.
2. **Analogue Multiplexer** — selects a CD74HC4067 channel and reads the analogue output.
3. **Temperature Engine** — averages ADC samples, converts NTC resistance to temperature and reports invalid readings.
4. **Analysis engines (planned)** — statistics, deviations, tolerance checks and thermal response.
5. **Interface and storage layers (planned)** — OLED, physical buttons, SD-card logging and optional Serial Monitor commands.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for implementation responsibilities and design rules.

## Hardware repository

[Temperature Uniformity Breakout Module — KiCad hardware design](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Module)

## Maintainer

**Nazarious Naphiyo**  
Biomedical Engineering | Hardware Design and Embedded Systems
