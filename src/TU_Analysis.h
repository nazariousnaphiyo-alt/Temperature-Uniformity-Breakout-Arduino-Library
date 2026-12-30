#ifndef TU_ANALYSIS_H
#define TU_ANALYSIS_H
#include <Arduino.h>
#include "TU_Types.h"

namespace TU {
struct ChamberStatistics {
  bool valid;
  uint8_t validCount;
  uint8_t invalidCount;
  float minimumC;
  float maximumC;
  float averageC;
  float spreadC;
};
struct SensorAssessment {
  bool valid;
  bool withinTarget;
  float deviationFromAverageC;
  float deviationFromTargetC;
};
struct WarmupResult {
  bool running;
  bool targetReached;
  bool stable;
  bool timedOut;
  uint32_t elapsedMs;
  uint32_t timeToFirstTargetMs;
  uint32_t timeToStableMs;
  float initialAmbientC;
  float initialChamberC;
  float maximumChamberC;
  float ambientToChamberRiseC;
  float stabilitySpreadC;
};
}

class TU_Analysis {
public:
  TU_Analysis();
  bool calculate(const TU::SensorConfig *configs,const TU::SensorReading *readings,uint8_t count,
                 float targetC,float toleranceC,TU::ChamberStatistics &stats,
                 TU::SensorAssessment *assessments);
  void startWarmup(uint32_t nowMs,float ambientC,float chamberC,float targetC,
                   float toleranceC,uint32_t stabilityDurationMs,uint32_t timeoutMs);
  void updateWarmup(uint32_t nowMs,const TU::ChamberStatistics &stats,float ambientC);
  void stopWarmup();
  const TU::WarmupResult &warmupResult() const;
private:
  TU::WarmupResult _warmup;
  float _targetC,_toleranceC;
  uint32_t _stabilityDurationMs,_timeoutMs,_stableSinceMs;
  float _stableMin,_stableMax;
};
#endif
