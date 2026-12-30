#include "TU_Analysis.h"
#include <math.h>
TU_Analysis::TU_Analysis():_targetC(0),_toleranceC(0),_stableMin(0),_stableMax(0),_startedAtMs(0),_stabilityDurationMs(0),_timeoutMs(0),_stableSinceMs(0),_inBand(false){
 _warmup.running=false;_warmup.targetReached=false;_warmup.stable=false;_warmup.timedOut=false;
 _warmup.elapsedMs=0;_warmup.timeToFirstTargetMs=0;_warmup.timeToStableMs=0;
 _warmup.initialAmbientC=NAN;_warmup.initialChamberC=NAN;_warmup.maximumChamberC=NAN;
 _warmup.ambientToChamberRiseC=NAN;_warmup.stabilitySpreadC=NAN;_warmup.maximumOvershootC=NAN;
}
bool TU_Analysis::calculate(const TU::SensorConfig *c,const TU::SensorReading *r,uint8_t n,float target,float tol,TU::ChamberStatistics &s,TU::SensorAssessment *a){
 s.valid=false;s.validCount=0;s.invalidCount=0;s.minimumC=INFINITY;s.maximumC=-INFINITY;s.averageC=0;s.spreadC=NAN;
 if(!c||!r||!a||!isfinite(target)||!isfinite(tol)||tol<0)return false;
 float sum=0;
 for(uint8_t i=0;i<n;++i){
  a[i].valid=false;a[i].withinTarget=false;a[i].deviationFromAverageC=NAN;a[i].deviationFromTargetC=NAN;
  if(c[i].role!=TU::SENSOR_CHAMBER)continue;
  if(!r[i].valid||!isfinite(r[i].temperatureC)){++s.invalidCount;continue;}
  a[i].valid=true;float t=r[i].temperatureC;sum+=t;++s.validCount;
  if(t<s.minimumC)s.minimumC=t;if(t>s.maximumC)s.maximumC=t;
 }
 if(s.validCount==0)return false;
 s.averageC=sum/s.validCount;s.spreadC=s.maximumC-s.minimumC;s.valid=true;
 for(uint8_t i=0;i<n;++i)if(a[i].valid){
  float t=r[i].temperatureC;a[i].deviationFromAverageC=t-s.averageC;
  a[i].deviationFromTargetC=t-target;a[i].withinTarget=fabs(a[i].deviationFromTargetC)<=tol;
 }
 return true;
}
void TU_Analysis::startWarmup(uint32_t now,float ambient,float chamber,float target,float tol,uint32_t stableMs,uint32_t timeoutMs){
 _targetC=target;_toleranceC=tol;_stabilityDurationMs=stableMs;_timeoutMs=timeoutMs;
 _startedAtMs=now;_stableSinceMs=0;_inBand=false;
 _warmup.running=true;_warmup.targetReached=false;_warmup.stable=false;_warmup.timedOut=false;
 _warmup.elapsedMs=0;_warmup.timeToFirstTargetMs=0;_warmup.timeToStableMs=0;
 _warmup.initialAmbientC=ambient;_warmup.initialChamberC=chamber;_warmup.maximumChamberC=chamber;
 _warmup.ambientToChamberRiseC=isfinite(ambient)?chamber-ambient:NAN;_warmup.stabilitySpreadC=NAN;_warmup.maximumOvershootC=0.0f;
}
void TU_Analysis::updateWarmup(uint32_t now,const TU::ChamberStatistics &s,float ambient){
 if(!_warmup.running)return;
 _warmup.elapsedMs=now-_startedAtMs;
 if(_timeoutMs>0&&_warmup.elapsedMs>=_timeoutMs){_warmup.timedOut=true;_warmup.running=false;return;}
 // A missing/faulted chamber sensor invalidates the stability observation.
 if(!s.valid||s.invalidCount>0){_inBand=false;_stableSinceMs=0;_warmup.stabilitySpreadC=NAN;return;}
 if(s.maximumC>_warmup.maximumChamberC)_warmup.maximumChamberC=s.maximumC;\n _warmup.maximumOvershootC=_warmup.maximumChamberC>_targetC?_warmup.maximumChamberC-_targetC:0.0f;
 if(isfinite(ambient))_warmup.ambientToChamberRiseC=s.averageC-ambient;
 const bool inBand=s.minimumC>=_targetC-_toleranceC&&s.maximumC<=_targetC+_toleranceC;
 if(inBand){
  if(!_warmup.targetReached){_warmup.targetReached=true;_warmup.timeToFirstTargetMs=_warmup.elapsedMs;}
  if(!_inBand){_inBand=true;_stableSinceMs=now;_stableMin=s.minimumC;_stableMax=s.maximumC;}
  if(s.minimumC<_stableMin)_stableMin=s.minimumC;if(s.maximumC>_stableMax)_stableMax=s.maximumC;
  _warmup.stabilitySpreadC=_stableMax-_stableMin;
  if((uint32_t)(now-_stableSinceMs)>=_stabilityDurationMs){_warmup.stable=true;_warmup.timeToStableMs=_warmup.elapsedMs;_warmup.running=false;}
 }else{_inBand=false;_stableSinceMs=0;_warmup.stabilitySpreadC=NAN;}
}
void TU_Analysis::stopWarmup(){_warmup.running=false;}
const TU::WarmupResult &TU_Analysis::warmupResult()const{return _warmup;}
