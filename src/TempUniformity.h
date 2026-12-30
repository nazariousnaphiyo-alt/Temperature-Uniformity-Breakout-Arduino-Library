#ifndef TEMP_UNIFORMITY_H
#define TEMP_UNIFORMITY_H

#include <Arduino.h>
#include "TU_Types.h"
#include "TU_AnalogMux4067.h"
#include "TU_SensorManager.h"
#include "TU_TemperatureEngine.h"

class TempUniformity {
public:
  TempUniformity();

  bool begin(uint8_t signalPin, uint8_t s0Pin, uint8_t s1Pin,
             uint8_t s2Pin, uint8_t s3Pin, uint16_t adcMax = 1023);

  bool addSensor(uint8_t muxChannel, TU::SensorRole role,
                 const char *location, float nominalResistanceOhms,
                 float beta, float nominalTemperatureC,
                 float seriesResistanceOhms,
                 TU::DividerOrientation divider = TU::NTC_TO_GND);

  void setSampling(uint8_t samples, uint16_t settleMicroseconds = 80);
  bool update();

  uint8_t sensorCount() const;
  bool getSensorConfig(uint8_t index, TU::SensorConfig &config) const;
  bool getReading(uint8_t index, TU::SensorReading &reading) const;

private:
  TU_AnalogMux4067 _multiplexer;
  TU_SensorManager _sensors;
  TU_TemperatureEngine _temperatureEngine;
};

#endif
