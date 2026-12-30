#ifndef TU_SENSOR_MANAGER_H
#define TU_SENSOR_MANAGER_H
#include <Arduino.h>
#include "TU_Types.h"
class TU_SensorManager {
public:
 TU_SensorManager(); void clear();
 bool addSensor(uint8_t muxChannel,TU::SensorId sensorId,TU::SensorRole role,const char *location,float r0,float beta,float t0,float seriesR,TU::DividerOrientation divider);
 bool removeSensor(uint8_t index);
 uint8_t count()const;
 bool getConfig(uint8_t index,TU::SensorConfig &config)const;
 bool setReading(uint8_t index,const TU::SensorReading &reading);
 bool getReading(uint8_t index,TU::SensorReading &reading)const;
private:
 TU::SensorConfig _configs[TU::MAX_SENSORS];
 TU::SensorReading _readings[TU::MAX_SENSORS];
 uint8_t _count;
};
#endif
