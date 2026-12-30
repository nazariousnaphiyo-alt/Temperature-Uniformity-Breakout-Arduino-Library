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
 bool begin();
 bool setNtcParameters(float nominalResistanceOhms,float beta,float nominalTemperatureC=25.0f,float seriesResistanceOhms=10000.0f,TU::DividerOrientation divider=TU::NTC_TO_GND);
 bool enableSensor(TU::SensorId sensor,TU::SensorRole role=TU::SENSOR_CHAMBER,const char *location=nullptr);
 bool disableSensor(TU::SensorId sensor);
 void setSampling(uint8_t samples,uint16_t settleMicroseconds=100);
 void setTargetTemperature(float targetC,float toleranceC);
 float targetTemperature()const;
 float targetTolerance()const;
 bool update();
 uint8_t sensorCount()const;
 bool getSensorConfig(uint8_t index,TU::SensorConfig &config)const;
 bool getReading(uint8_t index,TU::SensorReading &reading)const;
 bool getReading(TU::SensorId sensor,TU::SensorReading &reading)const;
 bool getSensorConfig(TU::SensorId sensor,TU::SensorConfig &config)const;
private:
 int8_t findSensor(TU::SensorId sensor)const;
 TU_AnalogMux4067 _multiplexer;
 TU_SensorManager _sensors;
 TU_TemperatureEngine _temperatureEngine;
 float _targetC,_toleranceC,_r0,_beta,_t0,_seriesR;
 TU::DividerOrientation _divider;
 bool _ntcParametersReady;
};
#endif
