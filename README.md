# Temperature Uniformity Breakout Arduino Library

An Arduino library for configuring, monitoring and evaluating temperature distribution across multiple measurement locations using the **Temperature Uniformity Breakout Module**.

The library is intended for thermal systems where one temperature reading is not enough to understand performance. It is designed to help identify hot spots, cold spots, temperature deviations and the time a system takes to reach and maintain a target temperature.

The library is being developed as a reusable software layer. It should support different thermal applications rather than being restricted to one device or one type of chamber.

> **Development status:** Version 1.0.0 specification. The feature set and architecture described here define the intended first release. The implementation and final public API are still under development; the example calls and serial commands below are illustrative, not a released interface.

## 1. Project purpose

The Temperature Uniformity Breakout Module provides multiple temperature measurement points distributed across a thermal system. The Arduino library will manage those sensors, process their readings, calculate temperature statistics and deviations, assess readings against user-defined limits, and support thermal response tests.

Typical applications include:

- Neonatal and laboratory incubators
- Environmental and climatic chambers
- Ovens and heating enclosures
- Refrigerated or temperature-controlled storage
- Other systems where temperature distribution and warm-up behaviour need to be assessed

The module is intended as a measurement and assessment tool. It does not, by itself, certify that a thermal system or medical device complies with a particular standard.

## 2. Planned Version 1.0.0 features

### 2.1 Configurable sensor management

The library will allow the application to configure the number of connected temperature sensors rather than forcing every project to use a fixed sensor count.

Planned capabilities:

- Set the number of active sensors during setup.
- Register and identify individual sensors.
- Assign each sensor a measurement role, such as chamber or ambient.
- Give each sensor a human-readable location label.
- Associate readings with their sensor identity and assigned location.
- Support multiple chamber measurement points and an optional ambient reference sensor.

Example of the intended configuration style (illustrative API only):

```cpp
TempUniformity module;

module.begin(4);

module.setNTC1(CHAMBER, "Centre");
module.setNTC2(CHAMBER, "Top Left");
module.setNTC3(CHAMBER, "Bottom Right");
module.setNTC4(AMBIENT, "Room");
```

The final API may use a registration method or sensor configuration objects. The important requirement is that sensor count, role and location are configurable.

### 2.2 Temperature acquisition and processing

The library will provide a common layer for reading and processing the configured temperature sensors.

The sensor configuration will need to account for the electrical and temperature-conversion characteristics of the selected NTC thermistors, including the appropriate thermistor parameters and measurement-circuit settings.

The processing layer will make readings available to the analysis functions and user interfaces. Invalid or unavailable readings should be identifiable rather than silently treated as valid temperatures.

### 2.3 Target temperature and tolerance

The user will be able to configure:

- Target temperature
- Acceptable positive and negative tolerance

For example, a target of 37.0 °C with a tolerance of ±0.5 °C defines an acceptable range of 36.5 °C to 37.5 °C.

The library will assess individual sensor readings and the overall chamber condition against the configured range. The assessment should make it possible to identify a location that is outside tolerance even when the average temperature is within range.

### 2.4 Temperature uniformity statistics

For the selected chamber sensors, the library will calculate:

- **Minimum temperature:** the lowest valid chamber reading.
- **Maximum temperature:** the highest valid chamber reading.
- **Average temperature:** the arithmetic mean of valid chamber readings.
- **Temperature spread:** maximum minus minimum.
- **Individual deviation:** each sensor's difference from the average and, where useful, from the configured target.

The calculations will use chamber sensors for chamber statistics. An ambient reference sensor will be reported separately and will not be included in the chamber average by default.

### 2.5 Tolerance assessment

The library will evaluate temperature conditions against the configured target and tolerance.

The assessment should distinguish between:

- Individual sensor readings within tolerance
- Individual sensor readings outside tolerance
- All monitored chamber locations within tolerance
- One or more chamber locations outside tolerance
- Insufficient or invalid sensor data to make a reliable assessment

This avoids relying on the average alone, which can hide local hot or cold spots.

### 2.6 Sensor location mapping

Every registered sensor can be assigned a location label. The library will make it possible to present results in a location-labelled format, for example:

| Sensor | Assigned location | Temperature | Deviation from average | Assessment |
|---|---|---:|---:|---|
| NTC 1 | Centre | 36.9 °C | +0.1 °C | Within range |
| NTC 2 | Top left | 37.3 °C | +0.5 °C | Within range |
| NTC 3 | Bottom right | 36.4 °C | -0.4 °C | Outside range* |

*Illustrative values only. The final assessment depends on the configured target and tolerance.

Location labels will help users identify where temperature variation occurs instead of seeing only anonymous sensor numbers.

### 2.7 Ambient reference and thermal response analysis

A sensor can be assigned to measure ambient temperature outside the chamber or thermal system. The library will keep this reference separate from chamber measurements.

The thermal response feature will support a test that:

1. Records the initial ambient temperature.
2. Records the initial chamber temperature and test start time.
3. Monitors chamber temperature as the system warms up.
4. Detects when the configured target range is reached.
5. Confirms that the target condition remains satisfied for a configurable stability period.
6. Calculates and reports the elapsed time to reach the target and the time required to satisfy the stability condition.

Planned thermal response measurements include:

- Initial ambient temperature
- Initial chamber temperature
- Target temperature and tolerance
- Time to first reach the target range
- Time to stable target condition
- Maximum temperature and overshoot during warm-up
- Temperature variation during the stability period
- Ambient-to-chamber temperature difference

The library should distinguish **first reaching the target range** from **reaching a stable condition**. A brief crossing of the target should not automatically be reported as a successful warm-up.

### 2.8 OLED display support

The library will support presenting key information on the module's OLED interface.

The display layer is intended to show information such as:

- Configured target temperature and tolerance
- Individual sensor readings and location labels
- Minimum, maximum and average chamber temperatures
- Sensor deviations and tolerance status
- Ambient temperature
- Thermal response test progress and results
- Sensor or logging errors where applicable

Display handling should be separated from the core temperature calculations so that the analysis logic is not dependent on the display.

### 2.9 Physical-button operation

The module is intended to work as a standalone instrument using its OLED and physical buttons.

The user interface will support the normal operating workflow, including configuring the target and tolerance, viewing readings and statistics, and operating thermal response tests. The module should not require a computer or Serial Monitor for normal operation.

### 2.10 SD-card data logging

The library will support saving measurement and test data to an SD card.

The intended records include:

- Timestamp
- Sensor identity and location
- Individual temperature readings
- Ambient reference temperature
- Target and tolerance settings
- Minimum, maximum and average chamber temperatures
- Temperature spread and deviations
- Tolerance assessment
- Thermal response test events and results

The log format should be structured and suitable for later inspection or analysis on a computer. The implementation should report SD-card initialisation and write failures rather than silently losing data.

### 2.11 Serial Monitor configuration and control

In addition to the standalone OLED-and-button interface, the library will provide an optional serial command interface for configuration, testing and debugging.

A user will be able to connect the Arduino to a computer over USB and send commands through the Arduino IDE Serial Monitor. The command interface is an additional control method, not a requirement for normal operation.

Illustrative commands (the final command syntax will be documented when implemented):

```text
SET TARGET 37.0
SET TOLERANCE 0.5
SET SENSOR COUNT 4
SET SENSOR 1 CHAMBER CENTRE
SET SENSOR 2 CHAMBER TOP
SET SENSOR 3 CHAMBER BOTTOM
SET SENSOR 4 AMBIENT ROOM
START TEST
GET STATUS
```

The Arduino may return a structured status summary containing the configured target, tolerance, sensor readings, statistics and assessment.

**Important design rule:** Serial commands and the OLED/button interface should call the same underlying library functions. They must not become separate implementations of the control logic. The serial interface should also be optional so that the module remains fully usable without a connected computer.

## 3. Planned software architecture

The library will be organised into modules with clear responsibilities.

| Component | Responsibility |
|---|---|
| Sensor Manager | Sensor registration, configurable sensor count, roles and location labels |
| Temperature Engine | Sensor acquisition, temperature conversion and reading validity |
| Statistics Engine | Minimum, maximum, average and temperature spread |
| Deviation and Tolerance Engine | Per-sensor deviations and target-range assessment |
| Thermal Response Engine | Warm-up timing, target detection, overshoot and stability confirmation |
| Display Manager | OLED presentation |
| Data Logger | Timestamped SD-card records and logging status |
| Command Interface | Optional Serial Monitor commands for configuration and diagnostics |
| User Input Manager | Physical-button input and menu interaction |

The core measurement and analysis logic should remain independent of the display, buttons, SD card and serial interface wherever practical. This separation will make the library easier to maintain and allow individual components to be tested.

## 4. Intended operating workflow

A typical use of the module is expected to follow this sequence:

1. Initialise the library and connected hardware.
2. Configure the active sensor count.
3. Assign each sensor a role and location.
4. Configure the target temperature and tolerance.
5. Start temperature monitoring.
6. Review individual readings and chamber statistics.
7. Inspect deviations and identify locations outside tolerance.
8. Run a thermal response test when required.
9. Save readings and test results to the SD card.
10. Review the recorded data to evaluate temperature distribution and system response.

## 5. Design principles

Version 1.0.0 is being designed around these principles:

- **Configurable:** support different sensor counts and location assignments.
- **Reusable:** do not hard-code the library to an incubator or a single thermal application.
- **Modular:** keep acquisition, analysis, display, logging and user interfaces as separate responsibilities.
- **Location-aware:** preserve the relationship between a sensor reading and its physical measurement location.
- **Transparent:** report individual readings and deviations, not just an average.
- **Reliable:** identify invalid sensor readings and interface failures.
- **Dual-interface:** support standalone physical operation and optional serial configuration.
- **Expandable:** provide a foundation for future features without making the first release unnecessarily complex.

## 6. Hardware and integration

This library is being developed for the Temperature Uniformity Breakout Module and its supported Arduino-based controller.

The exact supported microcontrollers, thermistor configurations, OLED driver, SD-card interface, button mapping and pin assignments will be documented alongside the implementation. These details should be taken from the final hardware and firmware configuration rather than assumed from the illustrative examples in this README.

Hardware repository: [Temperature Uniformity Breakout Module](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Module)

## 7. Installation

Installation instructions will be added once the first library implementation is ready. The library is not yet being presented as an installable Arduino Library Manager release.

During development, the repository can be downloaded or cloned for inspection:

```bash
git clone https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Arduino-Library.git
```

## 8. Example usage

The following is a conceptual illustration of the intended configuration workflow, not code guaranteed to compile against the current repository:

```cpp
#include <TempUniformity.h>

TempUniformity module;

void setup() {
  Serial.begin(115200);

  module.begin(4);

  module.setNTC1(CHAMBER, "Centre");
  module.setNTC2(CHAMBER, "Top Left");
  module.setNTC3(CHAMBER, "Bottom Right");
  module.setNTC4(AMBIENT, "Room");

  module.setTargetTemperature(37.0);
  module.setTolerance(0.5);
}

void loop() {
  module.update();

  // Read processed values and assessment through the final API.
  // Display and logging workflows will be added as they are implemented.
}
```

The final header names, class methods, sensor configuration calls and example sketches will be updated to match the implemented API before the 1.0.0 release.

## 9. Version 1.0.0 release scope

The first release is intended to establish the complete core workflow:

- Configurable multi-sensor registration and location assignment
- Chamber and ambient sensor roles
- Temperature acquisition and processing
- Target temperature and tolerance configuration
- Minimum, maximum, average and temperature spread calculations
- Individual sensor deviation and tolerance assessment
- Location-labelled measurement results
- Ambient-to-target thermal response timing
- Target stability confirmation and overshoot reporting
- OLED and physical-button operation
- SD-card data logging
- Optional Serial Monitor configuration and diagnostics

A feature should only be marked as implemented when it is present in the code and has been tested. This README describes the Version 1.0.0 target and will be revised as implementation decisions and verified behaviour are finalised.

## 10. Repository

**Arduino library:** [Temperature-Uniformity-Breakout-Arduino-Library](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Arduino-Library)

**Hardware module:** [Temperature-Uniformity-Breakout-Module](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Module)

