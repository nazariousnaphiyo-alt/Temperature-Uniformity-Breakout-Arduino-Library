#ifndef TU_BOARD_SERVICES_H
#define TU_BOARD_SERVICES_H
#include <Arduino.h>
#include <SD.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>
#include "TU_Types.h"
#include "TU_Analysis.h"
class TU_BoardServices {
public:
 TU_BoardServices();
 bool begin();
 void updateButtons();
 bool takeOk(); bool takeDown(); bool takeUp();
 bool beginLog(); void endLog(); bool isLogging()const; bool sdAvailable()const;
 void logSample(uint32_t elapsedMs,float target,float tolerance,const TU::SensorConfig *c,const TU::SensorReading *r,const TU::SensorAssessment *a,uint8_t n,const TU::ChamberStatistics &s,const TU::WarmupResult &w);
 void render(uint8_t page,const TU::SensorConfig *c,const TU::SensorReading *r,const TU::SensorAssessment *a,uint8_t n,const TU::ChamberStatistics &s,const TU::WarmupResult &w,float target,float tolerance);
private:
 SSD1306AsciiWire _oled;
 File _log;
 bool _sdReady,_logging,_ok,_down,_up,_lastOk,_lastDown,_lastUp;
 uint32_t _lastDebounce,_logStartedMs;
 bool pressed(uint8_t pin,bool &lastState);
};
#endif
