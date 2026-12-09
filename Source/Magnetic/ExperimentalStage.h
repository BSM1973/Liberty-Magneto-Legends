#pragma once
#include "MachineDSPProfiles.h"
#include <cmath>
#include <algorithm>
namespace magneto::magnetic {
// Native 1x candidate; no dynamic allocation, independent per-slot/path/channel.
// Model changes currently reset memory at block boundaries, not crossfaded.
class ExperimentalStage {
 TapeFormulation tape;HeadBump head;float profileAmount=0;double dcPole=0,previousInput=0,previousOutput=0;
public:
 void prepare(double rate,int id) noexcept {
  auto p=machineDSP(id);profileAmount=p.amount;tape.prepare(p.formulation);head.prepare(rate,p.headHz,p.headGain,p.headQ);
  dcPole=std::exp(-6.283185307179586*10/std::max(8000.,rate));previousInput=previousOutput=0;
 }
 float process(float x,float in,float drive,float out,float mix,float active) noexcept {
  const float driven=x*in;
  const float colored=head.process(tape.process(driven,profileAmount));
  double dc=double(colored)-previousInput+dcPole*previousOutput;
  previousInput=colored;previousOutput=std::abs(dc)<1.e-25?0:dc;
  const float amount=std::clamp(drive/24.f,0.f,1.f);
  const float wet=(driven+amount*(float(dc)-driven))*out;
  return x+mix*active*(wet-x);
 }
};
}
