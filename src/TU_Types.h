#ifndef TU_TYPES_H
#define TU_TYPES_H
#include <Arduino.h>
namespace TU {
static const uint8_t MAX_SENSORS = 9;
static const uint8_t LABEL_LENGTH = 23;
enum SensorId : uint8_t { NTC1=0, NTC2, NTC3, NTC4, NTC5, NTC6, NTC7, NTC8, NTC9 };
enum SensorRole : uint8_t { SENSOR_CHAMBER=0, SENSOR_AMBIENT=1 };
enum DividerOrientation : uint8_t { NTC_TO_GND=0, NTC_TO_VCC=1 };
enum SensorStatus : uint8_t {
  SENSOR_OK=0, SENSOR_NOT_CONFIGURED, SENSOR_OPEN_CIRCUIT,
  SENSOR_SHORT_CIRCUIT, SENSOR_INVALID_CONFIGURATION, SENSOR_INVALID_TEMPERATURE
};
struct SensorConfig {
  SensorId sensorId;
  uint8_t muxChannel;
  SensorRole role;
  char location[LABEL_LENGTH+1];
  float nominalResistanceOhms;
  float beta;
  float nominalTemperatureC;
  float seriesResistanceOhms;
  DividerOrientation divider;
};
struct SensorReading { uint16_t rawADC; float temperatureC; SensorStatus status; bool valid; };
}
#endif
