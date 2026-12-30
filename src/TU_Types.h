#ifndef TU_TYPES_H
#define TU_TYPES_H

#include <Arduino.h>

namespace TU {

static const uint8_t MAX_SENSORS = 16;
static const uint8_t LABEL_LENGTH = 23;

enum SensorRole : uint8_t {
  SENSOR_CHAMBER = 0,
  SENSOR_AMBIENT = 1
};

enum DividerOrientation : uint8_t {
  NTC_TO_GND = 0, // VCC -> fixed resistor -> ADC node -> NTC -> GND
  NTC_TO_VCC = 1  // VCC -> NTC -> ADC node -> fixed resistor -> GND
};

enum SensorStatus : uint8_t {
  SENSOR_OK = 0,
  SENSOR_NOT_CONFIGURED,
  SENSOR_OPEN_CIRCUIT,
  SENSOR_SHORT_CIRCUIT,
  SENSOR_INVALID_CONFIGURATION,
  SENSOR_INVALID_TEMPERATURE
};

struct SensorConfig {
  uint8_t muxChannel;
  SensorRole role;
  char location[LABEL_LENGTH + 1];
  float nominalResistanceOhms; // NTC resistance at nominalTemperatureC
  float beta;
  float nominalTemperatureC;
  float seriesResistanceOhms;
  DividerOrientation divider;
};

struct SensorReading {
  uint16_t rawADC;
  float temperatureC;
  SensorStatus status;
  bool valid;
};

} // namespace TU

#endif
