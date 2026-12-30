# Temperature Uniformity Breakout Arduino Library

Board-specific firmware library for the standalone Temperature Uniformity Breakout Module V1.0.0. The PCB contains an Arduino Nano Every, CD74HC4067 analogue multiplexer, nine 10 kOhm NTC inputs, I2C OLED, three push-buttons and a microSD module.

PCB connections are fixed. A sketch selects physical NTC identifiers (NTC1 ... NTC9); it does not configure Arduino pins or multiplexer address pins. This board is not designed to accept arbitrary external sensor modules.

## Fixed PCB connections

| Function | Nano Every pin |
|---|---|
| Multiplexer COM | A0 |
| Multiplexer S0/S1/S2/S3 | D9/D8/D7/D6 |
| Multiplexer enable | GND |
| SW1 OK / SW2 SET(-) / SW3 SET(+) | D3/D4/D5 |
| Buzzer | D2 |
| OLED SDA/SCL | A4/A5 |
| microSD CS | D10 |
| microSD MOSI/MISO/SCK | D11/D12/D13 |

NTC1 maps to mux I0, NTC2 to I1, ... NTC9 to I8. The CD74HC4067 has sixteen channels, but this PCB has nine NTC measurement inputs.

## NTC configuration

The schematic specifies 10 kOhm NTC thermistors and 10 kOhm fixed divider resistors. The divider is +5 V → 10 kOhm fixed resistor → ADC node → NTC → GND.

**The schematic does not specify the NTC Beta value.** The example uses 3950 only as a placeholder. Replace it with the actual NTC datasheet value or a calibrated value before relying on temperature results.

## Quick start

    #include <TempUniformity.h>
    TempUniformity module;

    void setup() {
      module.begin();
      // Replace 3950 with the actual NTC Beta.
      module.setNtcParameters(10000.0f, 3950.0f, 25.0f,
                              10000.0f, TU::NTC_TO_GND);
      module.enableSensor(TU::NTC1, TU::SENSOR_CHAMBER, "Centre");
      module.enableSensor(TU::NTC2, TU::SENSOR_CHAMBER, "Top Left");
      module.enableSensor(TU::NTC3, TU::SENSOR_CHAMBER, "Top Right");
      module.enableSensor(TU::NTC9, TU::SENSOR_AMBIENT, "Ambient");
      module.setTargetTemperature(37.0f, 0.5f);
      module.setSampling(8, 120);
    }

    void loop() {
      module.update();
      module.updateUserInterface();
    }

## Implemented features

### Sensor acquisition
- Fixed board-level multiplexer pin map.
- Select any subset of the nine physical NTC inputs by NTC1 ... NTC9.
- Assign chamber or ambient role and a physical location label.
- Configure common NTC R0, Beta, reference temperature, divider resistor and orientation.
- ADC settling and sample averaging.
- Open-circuit, short-circuit and invalid-temperature status reporting.

### Chamber statistics and uniformity
- Chamber-only minimum, maximum, average and spread.
- Ambient sensors are excluded from chamber statistics.
- Invalid chamber readings are excluded and counted separately.
- Per-sensor deviation from chamber average and target.
- Individual target-band status; a good average cannot hide an out-of-band sensor.

### Warm-up response
- Captures initial chamber average and ambient reference.
- Measures elapsed time from test start.
- Records first entry into the target band.
- Requires every configured chamber sensor to be valid and inside the target band for the full stability period before declaring stable.
- Resets the stability timer if a sensor leaves the band or a chamber sensor becomes invalid.
- Records maximum chamber temperature, maximum overshoot, ambient-to-chamber rise and the temperature envelope observed during the stability period.
- Configurable stability duration and timeout.

### OLED and buttons
The current OLED implementation uses SSD1306Ascii and is configured for a 128x64 SSD1306-compatible I2C display at address 0x3C. The KiCad design identifies a four-pin I2C OLED but does not specify its controller or address. Confirm these against the actual display before hardware validation.

Four OLED pages:
1. Overview: target, average, min/max, spread, test and SD state.
2. NTC1–NTC5 readings and individual target status.
3. NTC6–NTC9 readings and individual target status.
4. Test settings and warm-up information.

Button operation:
- OK: move between pages; on the settings page start/stop a warm-up test.
- SET (+): increase target by 0.1 °C on the settings page.
- SET (-): decrease target by 0.1 °C on the settings page.
- Target can also be set in code with setTargetTemperature().
- Target changes are locked while a warm-up test is running.

### microSD logging
When a test is started from the settings page, the library opens or appends to TEMPLOG.CSV if a card is detected. It records one sample per second, including:
- elapsed logging time in milliseconds (no real-time clock is fitted)
- target and tolerance
- sensor ID, role and location
- temperature, raw ADC and sensor status
- per-sensor deviations and individual target-band result
- chamber min/max/average/spread
- warm-up elapsed time, stable status, maximum overshoot and stability envelope

Logging stops when the test is stopped manually or reaches stable/timeout state. The module continues to operate without an SD card.

### Serial Monitor
The sketch can print live sensor data and analysis results through the normal Arduino Serial interface. V1 does not implement a serial command parser. Configuration is through sketch constants and physical buttons.

## Public API
- begin(): initialise fixed board connections, OLED, buttons and attempt SD initialisation.
- setNtcParameters(R0, beta, T0, Rseries, divider): configure the NTC model.
- enableSensor(TU::NTC1 ... TU::NTC9, role, location): select an onboard NTC.
- disableSensor(sensorId): stop acquiring a selected NTC.
- setSampling(samples, settleMicroseconds): configure ADC averaging.
- setTargetTemperature(targetC, toleranceC): set target and acceptable band.
- update(): acquire sensors and refresh statistics/warm-up analysis.
- statistics(): return chamber statistics and validity counts.
- getAssessment(sensorId, assessment): retrieve per-sensor deviations and target status.
- startWarmup(stabilityDurationMs, timeoutMs): start a thermal response test.
- stopWarmup(): stop the current test.
- warmupResult(): retrieve thermal response results.
- updateUserInterface(): poll buttons, render OLED and service SD logging.
- getReading() / getSensorConfig(): retrieve readings and sensor metadata.

## Build and validation
The library targets Arduino Nano Every (megaAVR core) and depends on SSD1306Ascii. SD and Wire are provided by the Arduino core.

GitHub Actions compiles the BasicSensorRead example for Nano Every. A successful CI compile is a software build check, not a substitute for validating the actual OLED controller/address, thermistor Beta, ADC calibration, SD module and PCB wiring on the physical board.

## Hardware repository
[Temperature Uniformity Breakout Module — KiCad hardware design](https://github.com/nazariousnaphiyo-alt/Temperature-Uniformity-Breakout-Module)

## Maintainer
Nazarious Naphiyo  
Biomedical Engineering | Hardware Design and Embedded Systems
