# Library Architecture

This document records the software boundaries for the Temperature Uniformity Breakout Arduino Library.

## 1. Design overview

The library is organised as a layered system:

```text
Application / Sketch
        |
        v
  TempUniformity API
        |
        +----------------------+
        |                      |
        v                      v
 Sensor Manager       Temperature Engine
                           |
                           v
                    CD74HC4067 Driver
                           |
                           v
                     Arduino ADC
```

The current implementation covers sensor registration, the CD74HC4067 interface and NTC temperature acquisition. Higher-level analysis and user-interface modules will be added on top of these foundations.

## 2. Module responsibilities

### TempUniformity façade

Files: `TempUniformity.h`, `TempUniformity.cpp`

Provides the public API used by an Arduino sketch. It owns the multiplexer driver, sensor manager and temperature engine, and forwards application calls to the appropriate component.

The façade should remain the normal entry point for users. Internal components can evolve without forcing application sketches to manage every internal object.

### Shared types

File: `TU_Types.h`

Defines common data structures and enumerations:

- Sensor role: chamber or ambient.
- NTC divider orientation.
- Sensor status.
- Sensor configuration.
- Latest sensor reading.

The maximum registration capacity is currently 16, matching the channel count of one CD74HC4067.

### Sensor Manager

Files: `TU_SensorManager.h`, `TU_SensorManager.cpp`

Responsibilities:

- Register sensors against unique multiplexer channels.
- Store sensor role and physical location label.
- Store NTC conversion parameters.
- Store each sensor's latest reading and status.
- Provide indexed access to configuration and readings.

The manager does not perform ADC acquisition or temperature calculations.

### CD74HC4067 driver

Files: `TU_AnalogMux4067.h`, `TU_AnalogMux4067.cpp`

Responsibilities:

- Configure the analogue signal pin and four channel-select pins.
- Select a channel from 0 to 15.
- Allow the analogue signal to settle after switching.
- Discard the first conversion after channel switching.
- Average a configurable number of ADC samples.

The driver does not know whether a channel represents a chamber sensor or an ambient sensor. That mapping belongs to the Sensor Manager.

### Temperature Engine

Files: `TU_TemperatureEngine.h`, `TU_TemperatureEngine.cpp`

Responsibilities:

- Request ADC readings from the multiplexer driver.
- Convert each configured NTC divider reading to resistance.
- Convert resistance to temperature using the Beta equation.
- Detect ADC rail conditions and report likely open/short circuit faults.
- Store the latest result through the Sensor Manager.

The engine uses per-sensor values for nominal resistance, Beta, nominal temperature, fixed divider resistance and divider orientation. It must not silently assume that all thermistors have the same Beta value.

## 3. NTC conversion model

The current implementation uses the Beta equation:

```text
1/T = 1/T0 + (1/B) * ln(R/R0)
```

Where:

- `T` is the calculated temperature in kelvin.
- `T0` is the nominal reference temperature in kelvin.
- `B` is the thermistor Beta value.
- `R` is the calculated thermistor resistance.
- `R0` is the thermistor resistance at `T0`.

For the divider orientation where the fixed resistor is connected to VCC and the NTC is connected to ground:

```text
R_NTC = R_FIXED * ADC / (ADC_MAX - ADC)
```

For the opposite orientation:

```text
R_NTC = R_FIXED * (ADC_MAX - ADC) / ADC
```

The configured divider orientation must match the actual schematic and assembled circuit. The Beta equation is an approximation; use the thermistor manufacturer's specified Beta value or calibration data for the intended temperature range.

## 4. Current public API

The initial public API is intentionally small:

- `begin(...)` configures the multiplexer pins.
- `addSensor(...)` registers a sensor and its thermistor parameters.
- `setSampling(...)` configures ADC averaging and channel-settling delay.
- `update()` acquires and converts all registered sensors.
- `sensorCount()` reports the number of registered sensors.
- `getSensorConfig(...)` returns a sensor's configuration.
- `getReading(...)` returns the latest sensor reading.

The API is expected to grow as analysis, thermal response and user-interface features are implemented. Public method names should remain consistent once the 1.0.0 interface is frozen.

## 5. Planned extension points

### Statistics Engine

Will calculate chamber-only minimum, maximum, average and temperature spread. Ambient readings must remain separate from chamber statistics.

### Deviation and Tolerance Engine

Will calculate each chamber sensor's deviation from the chamber average and configured target. It must assess each location independently so an acceptable average cannot hide a local out-of-range reading.

### Thermal Response Engine

Will record initial ambient and chamber conditions, time to first enter the target range, and time to remain within the target range for a configurable stability period. Overshoot and stability variation will also be calculated.

### Display and Input Managers

Will support OLED presentation and physical-button navigation. The core analysis must not depend on a specific display library or button implementation.

### Data Logger

Will write timestamped sensor readings, location labels, settings, analysis results and test events to SD card. Logging errors must be observable by the application.

### Serial Command Interface

Will be an optional configuration and diagnostic layer. Serial commands and the OLED/button interface must call the same public configuration and control methods. Serial communication must not be required for standalone operation.

## 6. Engineering rules

1. Keep sensor acquisition, analysis, display, input and storage responsibilities separated.
2. Do not hard-code an incubator-specific sensor count or location map.
3. Keep ambient reference readings separate from chamber calculations by default.
4. Preserve sensor identity and location through every processing and logging stage.
5. Treat invalid sensor data as invalid; do not substitute zero or include it in statistics.
6. Make thermistor parameters explicit and configurable.
7. Avoid dynamic memory allocation in the core sensor path where practical.
8. Do not mark a feature as complete until it is implemented and tested on the target hardware.

## 7. Validation still required

The current code is an initial implementation and needs staged verification:

- Compile against the intended Arduino board package.
- Confirm the multiplexer select-pin mapping and signal pin against the final wiring.
- Confirm the physical mux-channel-to-sensor mapping.
- Confirm divider orientation against the schematic and assembled PCB.
- Enter the actual NTC Beta value and confirm the nominal resistance/reference temperature.
- Compare each channel against a suitable reference thermometer at multiple temperatures.
- Test open-circuit, short-circuit and disconnected-sensor behaviour.
- Check reading stability, mux settling delay and sample averaging under real wiring conditions.

These are firmware and hardware integration tests. They do not imply that the PCB design checks are incomplete.
