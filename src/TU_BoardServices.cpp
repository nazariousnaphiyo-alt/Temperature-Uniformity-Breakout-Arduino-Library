#include "TU_BoardServices.h"
#include "TU_BoardConfig.h"
#include <Wire.h>
TU_BoardServices::TU_BoardServices():_sdReady(false),_logging(false),_ok(false),_down(false),_up(false),_lastOk(false),_lastDown(false),_lastUp(false),_lastDebounce(0),_logStartedMs(0){}
bool TU_BoardServices::begin(){
 pinMode(TUBoard::BUTTON_1,INPUT_PULLUP);pinMode(TUBoard::BUTTON_2,INPUT_PULLUP);pinMode(TUBoard::BUTTON_3,INPUT_PULLUP);
 Wire.begin();_oled.begin(&Adafruit128x64,0x3C);_oled.setFont(Adafruit5x7);_oled.clear();_oled.println(F("Temp Uniformity"));
 _sdReady=SD.begin(TUBoard::SD_CS);return true;
}
bool TU_BoardServices::pressed(uint8_t pin,bool &last){bool now=digitalRead(pin)==LOW;bool edge=now&&!last;last=now;return edge;}
void TU_BoardServices::updateButtons(){
 uint32_t now=millis();if(now-_lastDebounce<35)return;
 bool o=pressed(TUBoard::BUTTON_1,_lastOk),d=pressed(TUBoard::BUTTON_2,_lastDown),u=pressed(TUBoard::BUTTON_3,_lastUp);
 if(o||d||u)_lastDebounce=now;_ok|=o;_down|=d;_up|=u;
}
bool TU_BoardServices::takeOk(){bool v=_ok;_ok=false;return v;}
bool TU_BoardServices::takeDown(){bool v=_down;_down=false;return v;}
bool TU_BoardServices::takeUp(){bool v=_up;_up=false;return v;}
bool TU_BoardServices::beginLog(){
 if(!_sdReady)return false;if(_logging)return true;
 _log=SD.open("TEMPLOG.CSV",FILE_WRITE);if(!_log)return false;
 if(_log.size()==0)_log.println(F("elapsed_ms,target_C,tolerance_C,sensor_id,role,location,temp_C,raw_adc,status,deviation_avg_C,deviation_target_C,within_target,min_C,max_C,avg_C,spread_C,warmup_ms,stable,max_overshoot_C,stability_spread_C"));
 _logging=true;_logStartedMs=millis();return true;
}
void TU_BoardServices::endLog(){if(_log){_log.flush();_log.close();}_logging=false;}
bool TU_BoardServices::isLogging()const{return _logging;}
bool TU_BoardServices::sdAvailable()const{return _sdReady;}
void TU_BoardServices::logSample(uint32_t ms,float target,float tol,const TU::SensorConfig *c,const TU::SensorReading *r,const TU::SensorAssessment *a,uint8_t n,const TU::ChamberStatistics &s,const TU::WarmupResult &w){
 if(!_logging||!_log)return;
 for(uint8_t i=0;i<n;++i){
  _log.print(ms-_logStartedMs);_log.print(',');_log.print(target,2);_log.print(',');_log.print(tol,2);_log.print(',');
  _log.print((uint8_t)c[i].sensorId+1);_log.print(',');_log.print(c[i].role==TU::SENSOR_AMBIENT?F("ambient"):F("chamber"));_log.print(',');
  _log.print(c[i].location);_log.print(',');if(r[i].valid)_log.print(r[i].temperatureC,2);_log.print(',');
  _log.print(r[i].rawADC);_log.print(',');_log.print((uint8_t)r[i].status);_log.print(',');
  if(a[i].valid){_log.print(a[i].deviationFromAverageC,2);_log.print(',');_log.print(a[i].deviationFromTargetC,2);_log.print(',');_log.print(a[i].withinTarget?1:0);}else _log.print(F(",,,"));
  _log.print(',');
  if(s.valid){_log.print(s.minimumC,2);_log.print(',');_log.print(s.maximumC,2);_log.print(',');_log.print(s.averageC,2);_log.print(',');_log.print(s.spreadC,2);}else _log.print(F(",,,"));
  _log.print(',');_log.print(w.elapsedMs);_log.print(',');_log.print(w.stable?1:0);_log.print(',');_log.print(w.maximumOvershootC,2);_log.print(',');_log.println(w.stabilitySpreadC,2);
 }
 _log.flush();
}
void TU_BoardServices::render(uint8_t page,const TU::SensorConfig *c,const TU::SensorReading *r,const TU::SensorAssessment *a,uint8_t n,const TU::ChamberStatistics &s,const TU::WarmupResult &w,float target,float tol){
 _oled.clear();_oled.setCursor(0,0);
 if(page==0){
  _oled.println(F("TEMP UNIFORMITY"));
  _oled.print(F("Target: "));_oled.print(target,1);_oled.print(F(" +/- "));_oled.println(tol,1);
  if(s.valid){_oled.print(F("Avg: "));_oled.println(s.averageC,2);_oled.print(F("Min/Max: "));_oled.print(s.minimumC,1);_oled.print('/');_oled.println(s.maximumC,1);_oled.print(F("Spread: "));_oled.println(s.spreadC,2);}else _oled.println(F("No chamber data"));
  _oled.print(F("Test: "));_oled.println(w.running?F("RUNNING"):(w.stable?F("STABLE"):(w.timedOut?F("TIMEOUT"):F("IDLE"))));
  _oled.print(F("SD: "));_oled.println(_logging?F("LOGGING"):(_sdReady?F("READY"):F("NO CARD")));
 }else if(page==1||page==2){
  _oled.println(page==1?F("SENSORS 1-5"):F("SENSORS 6-9"));
  for(uint8_t i=0;i<n;++i){
   uint8_t physicalId=(uint8_t)c[i].sensorId;
   if((page==1&&physicalId>=5)||(page==2&&physicalId<5))continue;
   _oled.print(c[i].location);_oled.print(':');
   if(r[i].valid){_oled.print(r[i].temperatureC,1);_oled.print('C');}
   else _oled.print(F("FAULT"));
   if(c[i].role==TU::SENSOR_CHAMBER&&a[i].valid)_oled.println(a[i].withinTarget?F(" OK"):F(" OUT"));
   else _oled.println();
  }
 }else{
  _oled.println(F("TEST SETTINGS"));
  _oled.print(F("Target: "));_oled.println(target,1);
  _oled.print(F("Tolerance: +/-"));_oled.println(tol,1);
  _oled.println(F("UP/DOWN: adjust"));
  _oled.println(F("OK: start/stop"));
  _oled.print(F("Elapsed: "));_oled.println(w.elapsedMs/1000);
  _oled.print(F("Overshoot: "));_oled.println(w.maximumOvershootC,1);
 }
}
