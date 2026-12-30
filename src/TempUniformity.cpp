#include "TempUniformity.h"
#include "TU_BoardConfig.h"
#include <stdio.h>
#include <math.h>
TempUniformity::TempUniformity():_temperatureEngine(_multiplexer,_sensors),_targetC(37.0f),_toleranceC(0.5f),_r0(10000.0f),_beta(0.0f),_t0(25.0f),_seriesR(10000.0f),_divider(TU::NTC_TO_GND),_ntcParametersReady(false){}
bool TempUniformity::begin(){_sensors.clear();return _multiplexer.begin();}
bool TempUniformity::setNtcParameters(float r0,float beta,float t0,float rs,TU::DividerOrientation div){
 if(!isfinite(r0)||!isfinite(beta)||!isfinite(t0)||!isfinite(rs)||r0<=0||beta<=0||t0<=-273.15f||rs<=0||(div!=TU::NTC_TO_GND&&div!=TU::NTC_TO_VCC))return false;
 _r0=r0;_beta=beta;_t0=t0;_seriesR=rs;_divider=div;_ntcParametersReady=true;return true;
}
bool TempUniformity::enableSensor(TU::SensorId id,TU::SensorRole role,const char *label){
 uint8_t n=(uint8_t)id;if(!_ntcParametersReady||n>=TUBoard::NTC_COUNT||findSensor(id)>=0||(role!=TU::SENSOR_CHAMBER&&role!=TU::SENSOR_AMBIENT))return false;
 char defaultLabel[TU::LABEL_LENGTH+1];
 if(label==nullptr||label[0]==0){snprintf(defaultLabel,sizeof(defaultLabel),"NTC%u",(unsigned)(n+1));label=defaultLabel;}
 return _sensors.addSensor(TUBoard::NTC_CHANNELS[n],id,role,label,_r0,_beta,_t0,_seriesR,_divider);
}
bool TempUniformity::disableSensor(TU::SensorId id){int8_t i=findSensor(id);return i>=0&&_sensors.removeSensor((uint8_t)i);}
int8_t TempUniformity::findSensor(TU::SensorId id)const{
 for(uint8_t i=0;i<_sensors.count();++i){TU::SensorConfig c;if(_sensors.getConfig(i,c)&&c.sensorId==id)return (int8_t)i;}return -1;
}
void TempUniformity::setSampling(uint8_t n,uint16_t us){_temperatureEngine.setSampling(n,us);}
void TempUniformity::setTargetTemperature(float target,float tolerance){if(isfinite(target)&&isfinite(tolerance)&&target>-273.15f&&tolerance>=0){_targetC=target;_toleranceC=tolerance;}}
float TempUniformity::targetTemperature()const{return _targetC;}
float TempUniformity::targetTolerance()const{return _toleranceC;}
bool TempUniformity::update(){return _temperatureEngine.update();}
uint8_t TempUniformity::sensorCount()const{return _sensors.count();}
bool TempUniformity::getSensorConfig(uint8_t i,TU::SensorConfig &c)const{return _sensors.getConfig(i,c);}
bool TempUniformity::getReading(uint8_t i,TU::SensorReading &r)const{return _sensors.getReading(i,r);}
bool TempUniformity::getReading(TU::SensorId id,TU::SensorReading &r)const{int8_t i=findSensor(id);return i>=0&&_sensors.getReading((uint8_t)i,r);}
bool TempUniformity::getSensorConfig(TU::SensorId id,TU::SensorConfig &c)const{int8_t i=findSensor(id);return i>=0&&_sensors.getConfig((uint8_t)i,c);}
