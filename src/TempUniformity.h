#ifndef TEMP_UNIFORMITY_H
#define TEMP_UNIFORMITY_H
#include <Arduino.h>
#include "TU_Types.h"
#include "TU_AnalogMux4067.h"
#include "TU_SensorManager.h"
#include "TU_TemperatureEngine.h"
#include "TU_Analysis.h"
#include "TU_BoardServices.h"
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
 bool calculateStatistics();
 const TU::ChamberStatistics &statistics()const;
 bool getAssessment(TU::SensorId sensor,TU::SensorAssessment &assessment)const;
 bool startWarmup(uint32_t stabilityDurationMs=300000UL,uint32_t timeoutMs=7200000UL);
 void stopWarmup();
 const TU::WarmupResult &warmupResult()const;
 void updateUserInterface();
 uint8_t sensorCount()const;
 bool getSensorConfig(uint8_t index,TU::SensorConfig &config)const;
 bool getReading(uint8_t index,TU::SensorReading &reading)const;
 bool getReading(TU::SensorId sensor,TU::SensorReading &reading)const;
 bool getSensorConfig(TU::SensorId sensor,TU::SensorConfig &config)const;
private:
 int8_t findSensor(TU::SensorId sensor)const;
 bool copySnapshot(TU::SensorConfig *configs,TU::SensorReading *readings)const;
 TU_AnalogMux4067 _multiplexer;
 TU_SensorManager _sensors;
 TU_TemperatureEngine _temperatureEngine;
 TU_Analysis _analysis;
 TU_BoardServices _board;
 TU::ChamberStatistics _stats;
 TU::SensorAssessment _assessments[TU::MAX_SENSORS];
 float _targetC,_toleranceC,_r0,_beta,_t0,_seriesR;
 TU::DividerOrientation _divider;
 bool _ntcParametersReady;
 uint8_t _page;
 uint32_t _lastRenderMs,_lastLogMs;
};
#endif
