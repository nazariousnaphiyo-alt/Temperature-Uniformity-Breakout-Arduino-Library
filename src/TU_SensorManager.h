#ifndef TU_SENSOR_MANAGER_H
#define TU_SENSOR_MANAGER_H

#include <Arduino.h>
#include "TU_Types.h"

class TU_SensorManager {
public:
  TU_SensorManager();

  void clear();
  bool addSensor(uint8_t muxChannel, TU::SensorRole role,
                 const char *location, float nominalResistanceOhms,
                 float beta, float nominalTemperatureC,
                 float seriesResistanceOhms,
                 TU::DividerOrientation divider);

  uint8_t count() const;
  bool getConfig(uint8_t index, TU::SensorConfig &config) const;
  bool setReading(uint8_t index, const TU::SensorReading &reading);
  bool getReading(uint8_t index, TU::SensorReading &reading) const;

private:
  TU::SensorConfig _configs[TU::MAX_SENSORS];
  TU::SensorReading _readings[TU::MAX_SENSORS];
  uint8_t _count;
};

#endif
