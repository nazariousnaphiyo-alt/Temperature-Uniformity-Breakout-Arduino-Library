#ifndef TU_TEMPERATURE_ENGINE_H
#define TU_TEMPERATURE_ENGINE_H

#include <Arduino.h>
#include "TU_Types.h"
#include "TU_AnalogMux4067.h"
#include "TU_SensorManager.h"

class TU_TemperatureEngine {
public:
  TU_TemperatureEngine(TU_AnalogMux4067 &multiplexer, TU_SensorManager &sensors);

  void setSampling(uint8_t samples, uint16_t settleMicroseconds = 80);
  bool update();
  static bool convertNtc(uint16_t rawADC, uint16_t adcMax,
                         const TU::SensorConfig &config,
                         float &temperatureC, TU::SensorStatus &status);

private:
  TU_AnalogMux4067 &_mux;
  TU_SensorManager &_sensors;
  uint8_t _samples;
  uint16_t _settleMicroseconds;
};

#endif
