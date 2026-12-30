#include "TU_AnalogMux4067.h"
#include "TU_BoardConfig.h"
TU_AnalogMux4067::TU_AnalogMux4067()
 : _signalPin(TUBoard::MUX_SIGNAL), _adcMax(1023), _ready(false) {
  _selectPins[0]=TUBoard::MUX_S0; _selectPins[1]=TUBoard::MUX_S1;
  _selectPins[2]=TUBoard::MUX_S2; _selectPins[3]=TUBoard::MUX_S3;
}
bool TU_AnalogMux4067::begin() {
  for(uint8_t i=0;i<4;++i){pinMode(_selectPins[i],OUTPUT);digitalWrite(_selectPins[i],LOW);}
  pinMode(_signalPin,INPUT); _ready=true; return true;
}
bool TU_AnalogMux4067::readChannel(uint8_t channel,uint16_t &rawValue,uint8_t samples,uint16_t settleMicroseconds){
  if(!_ready||channel>15||samples==0)return false;
  for(uint8_t bit=0;bit<4;++bit)digitalWrite(_selectPins[bit],(channel>>bit)&1);
  delayMicroseconds(settleMicroseconds); (void)analogRead(_signalPin);
  uint32_t total=0; for(uint8_t i=0;i<samples;++i)total+=(uint16_t)analogRead(_signalPin);
  rawValue=(uint16_t)(total/samples); return rawValue<=_adcMax;
}
uint16_t TU_AnalogMux4067::adcMaximum()const{return _adcMax;}
bool TU_AnalogMux4067::isReady()const{return _ready;}
