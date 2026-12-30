#include "TempUniformity.h"
#include "TU_BoardConfig.h"
#include <stdio.h>
#include <math.h>
TempUniformity::TempUniformity():_temperatureEngine(_multiplexer,_sensors),_targetC(37.0f),_toleranceC(0.5f),_r0(10000.0f),_beta(0.0f),_t0(25.0f),_seriesR(10000.0f),_divider(TU::NTC_TO_GND),_ntcParametersReady(false),_page(0),_lastRenderMs(0),_lastLogMs(0){
 _stats.valid=false;_stats.validCount=0;_stats.invalidCount=0;_stats.minimumC=NAN;_stats.maximumC=NAN;_stats.averageC=NAN;_stats.spreadC=NAN;
 for(uint8_t i=0;i<TU::MAX_SENSORS;++i){_assessments[i].valid=false;_assessments[i].withinTarget=false;_assessments[i].deviationFromAverageC=NAN;_assessments[i].deviationFromTargetC=NAN;}
}
bool TempUniformity::begin(){_sensors.clear();_multiplexer.begin();_board.begin();return _multiplexer.isReady();}
bool TempUniformity::setNtcParameters(float r0,float beta,float t0,float rs,TU::DividerOrientation div){
 if(!isfinite(r0)||!isfinite(beta)||!isfinite(t0)||!isfinite(rs)||r0<=0||beta<=0||t0<=-273.15f||rs<=0||(div!=TU::NTC_TO_GND&&div!=TU::NTC_TO_VCC))return false;
 _r0=r0;_beta=beta;_t0=t0;_seriesR=rs;_divider=div;_ntcParametersReady=true;return true;
}
bool TempUniformity::enableSensor(TU::SensorId id,TU::SensorRole role,const char *label){
 uint8_t n=(uint8_t)id;if(!_ntcParametersReady||n>=TUBoard::NTC_COUNT||findSensor(id)>=0||(role!=TU::SENSOR_CHAMBER&&role!=TU::SENSOR_AMBIENT))return false;
 char defaultLabel[TU::LABEL_LENGTH+1];if(label==nullptr||label[0]==0){snprintf(defaultLabel,sizeof(defaultLabel),"NTC%u",(unsigned)(n+1));label=defaultLabel;}
 return _sensors.addSensor(TUBoard::NTC_CHANNELS[n],id,role,label,_r0,_beta,_t0,_seriesR,_divider);
}
bool TempUniformity::disableSensor(TU::SensorId id){int8_t i=findSensor(id);return i>=0&&_sensors.removeSensor((uint8_t)i);}
int8_t TempUniformity::findSensor(TU::SensorId id)const{for(uint8_t i=0;i<_sensors.count();++i){TU::SensorConfig c;if(_sensors.getConfig(i,c)&&c.sensorId==id)return (int8_t)i;}return -1;}
void TempUniformity::setSampling(uint8_t n,uint16_t us){_temperatureEngine.setSampling(n,us);}
void TempUniformity::setTargetTemperature(float target,float tolerance){
 if(_analysis.warmupResult().running)return;
 if(isfinite(target)&&isfinite(tolerance)&&target>-273.15f&&tolerance>=0){_targetC=target;_toleranceC=tolerance;}
}
float TempUniformity::targetTemperature()const{return _targetC;}
float TempUniformity::targetTolerance()const{return _toleranceC;}
bool TempUniformity::copySnapshot(TU::SensorConfig *c,TU::SensorReading *r)const{
 if(!c||!r)return false;for(uint8_t i=0;i<_sensors.count();++i)if(!_sensors.getConfig(i,c[i])||!_sensors.getReading(i,r[i]))return false;return true;
}
bool TempUniformity::calculateStatistics(){
 TU::SensorConfig c[TU::MAX_SENSORS];TU::SensorReading r[TU::MAX_SENSORS];uint8_t n=_sensors.count();
 if(!copySnapshot(c,r)){_stats.valid=false;return false;}
 return _analysis.calculate(c,r,n,_targetC,_toleranceC,_stats,_assessments);
}
bool TempUniformity::update(){
 bool acquired=_temperatureEngine.update();calculateStatistics();
 float ambient=NAN;for(uint8_t i=0;i<_sensors.count();++i){TU::SensorConfig c;TU::SensorReading r;if(_sensors.getConfig(i,c)&&c.role==TU::SENSOR_AMBIENT&&_sensors.getReading(i,r)&&r.valid){ambient=r.temperatureC;break;}}
 _analysis.updateWarmup(millis(),_stats,ambient);
 return acquired;
}
const TU::ChamberStatistics &TempUniformity::statistics()const{return _stats;}
bool TempUniformity::getAssessment(TU::SensorId id,TU::SensorAssessment &a)const{int8_t i=findSensor(id);if(i<0)return false;a=_assessments[(uint8_t)i];return true;}
bool TempUniformity::startWarmup(uint32_t stableMs,uint32_t timeoutMs){
 if(!_stats.valid||_stats.validCount==0||_stats.invalidCount>0||_analysis.warmupResult().running)return false;
 float ambient=NAN;
 for(uint8_t i=0;i<_sensors.count();++i){TU::SensorConfig c;TU::SensorReading r;if(_sensors.getConfig(i,c)&&c.role==TU::SENSOR_AMBIENT&&_sensors.getReading(i,r)&&r.valid){ambient=r.temperatureC;break;}}
 _analysis.startWarmup(millis(),ambient,_stats.averageC,_targetC,_toleranceC,stableMs,timeoutMs);return true;
}
void TempUniformity::stopWarmup(){_analysis.stopWarmup();}
const TU::WarmupResult &TempUniformity::warmupResult()const{return _analysis.warmupResult();}
void TempUniformity::updateUserInterface(){
 _board.updateButtons();
 if(_board.takeOk()){
  if(_page==3){
   if(_analysis.warmupResult().running){stopWarmup();_board.endLog();}
   else if(startWarmup()&&_board.sdAvailable())_board.beginLog();
  }else _page=(_page+1)%4;
 }
 if(!_analysis.warmupResult().running){
  if(_board.takeDown()&&_page==3)setTargetTemperature(_targetC-0.1f,_toleranceC);
  if(_board.takeUp()&&_page==2)setTargetTemperature(_targetC+0.1f,_toleranceC);
 }else{_board.takeDown();_board.takeUp();}
 TU::SensorConfig c[TU::MAX_SENSORS];TU::SensorReading r[TU::MAX_SENSORS];uint8_t n=_sensors.count();
 if(copySnapshot(c,r)){
  const TU::WarmupResult &w=_analysis.warmupResult();
  if(_board.isLogging()&&(uint32_t)(millis()-_lastLogMs)>=1000){_board.logSample(millis(),_targetC,_toleranceC,c,r,_assessments,n,_stats,w);_lastLogMs=millis();}
  if(_board.isLogging()&&(w.stable||w.timedOut))_board.endLog();
  if((uint32_t)(millis()-_lastRenderMs)>=500){_board.render(_page,c,r,_assessments,n,_stats,w,_targetC,_toleranceC);_lastRenderMs=millis();}
 }
}
uint8_t TempUniformity::sensorCount()const{return _sensors.count();}
bool TempUniformity::getSensorConfig(uint8_t i,TU::SensorConfig &c)const{return _sensors.getConfig(i,c);}
bool TempUniformity::getReading(uint8_t i,TU::SensorReading &r)const{return _sensors.getReading(i,r);}
bool TempUniformity::getReading(TU::SensorId id,TU::SensorReading &r)const{int8_t i=findSensor(id);return i>=0&&_sensors.getReading((uint8_t)i,r);}
bool TempUniformity::getSensorConfig(TU::SensorId id,TU::SensorConfig &c)const{int8_t i=findSensor(id);return i>=0&&_sensors.getConfig((uint8_t)i,c);}
