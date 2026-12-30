#include "TU_SensorManager.h"
#include <string.h>
#include <math.h>
TU_SensorManager::TU_SensorManager():_count(0){clear();}
void TU_SensorManager::clear(){
 _count=0;
 for(uint8_t i=0;i<TU::MAX_SENSORS;++i){
  _configs[i].sensorId=TU::NTC1;_configs[i].muxChannel=0;_configs[i].role=TU::SENSOR_CHAMBER;
  _configs[i].location[0]='\\0';_configs[i].nominalResistanceOhms=0;_configs[i].beta=0;
  _configs[i].nominalTemperatureC=25;_configs[i].seriesResistanceOhms=0;_configs[i].divider=TU::NTC_TO_GND;
  _readings[i].rawADC=0;_readings[i].temperatureC=NAN;_readings[i].status=TU::SENSOR_NOT_CONFIGURED;_readings[i].valid=false;
 }
}
bool TU_SensorManager::addSensor(uint8_t channel,TU::SensorId id,TU::SensorRole role,const char *label,float r0,float beta,float t0,float rs,TU::DividerOrientation div){
 if(_count>=TU::MAX_SENSORS||channel>8||label==nullptr||label[0]=='\\0'||!isfinite(r0)||!isfinite(beta)||!isfinite(t0)||!isfinite(rs)||r0<=0||beta<=0||t0<=-273.15f||rs<=0||(role!=TU::SENSOR_CHAMBER&&role!=TU::SENSOR_AMBIENT)||(div!=TU::NTC_TO_GND&&div!=TU::NTC_TO_VCC))return false;
 for(uint8_t i=0;i<_count;++i)if(_configs[i].sensorId==id||_configs[i].muxChannel==channel)return false;
 TU::SensorConfig &c=_configs[_count];c.sensorId=id;c.muxChannel=channel;c.role=role;
 strncpy(c.location,label,TU::LABEL_LENGTH);c.location[TU::LABEL_LENGTH]='\\0';
 c.nominalResistanceOhms=r0;c.beta=beta;c.nominalTemperatureC=t0;c.seriesResistanceOhms=rs;c.divider=div;
 _readings[_count].rawADC=0;_readings[_count].temperatureC=NAN;_readings[_count].status=TU::SENSOR_NOT_CONFIGURED;_readings[_count].valid=false;
 ++_count;return true;
}
bool TU_SensorManager::removeSensor(uint8_t index){
 if(index>=_count)return false;
 for(uint8_t i=index;i+1<_count;++i){_configs[i]=_configs[i+1];_readings[i]=_readings[i+1];}
 --_count;return true;
}
uint8_t TU_SensorManager::count()const{return _count;}
bool TU_SensorManager::getConfig(uint8_t i,TU::SensorConfig &c)const{if(i>=_count)return false;c=_configs[i];return true;}
bool TU_SensorManager::setReading(uint8_t i,const TU::SensorReading &r){if(i>=_count)return false;_readings[i]=r;return true;}
bool TU_SensorManager::getReading(uint8_t i,TU::SensorReading &r)const{if(i>=_count)return false;r=_readings[i];return true;}
