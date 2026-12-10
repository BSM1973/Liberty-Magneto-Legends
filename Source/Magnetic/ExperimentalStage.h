#pragma once
#include "MachineDSPProfiles.h"
#include "FixedDelay.h"
#include <cmath>
#include <algorithm>
namespace magneto::magnetic {
// Prepared at the base audio rate; reusable zero-state coefficients.
struct PreparedStage {
 TapeFormulation tape;HeadBump head;TapeNoise noise;
 float amount=0,noiseRms=0;double dcPole=0;
 void prepare(double rate,int id) noexcept {
  auto p=machineDSP(id);amount=p.amount;noiseRms=p.noiseRms;
  noise.prepare(rate,123u);tape.prepare(p.formulation);head.prepare(rate,p.headHz,p.headGain,p.headQ);
  dcPole=std::exp(-6.283185307179586*10/std::max(8000.,rate));
 }
};
using PreparedStageBank=std::array<PreparedStage,80>;
// Native candidate with preallocated per-channel histories; crossfades are
// managed by ModelTransition. Cached coefficients avoid transcendental
// preparation work on the audio thread.
class ExperimentalStage {
 TapeFormulation tape;HeadBump head;TapeNoise noise;Oversampler os;FixedDelay<48> dryDelay,drivenDelay;float profileAmount=0,profileNoise=0;double dcPole=0,previousInput=0,previousOutput=0;
public:
 void configureOversampling(int factor){os.prepare(factor);dryDelay.prepare(unsigned(os.latency()));drivenDelay.prepare(unsigned(os.latency()));}
 void prepare(double rate,int id,uint32_t seed=123u) noexcept {
  PreparedStage prepared;prepared.prepare(rate,id);prepareCached(prepared,seed);
 }
 void prepareCached(const PreparedStage& p,uint32_t seed=123u) noexcept {
  os.reset();dryDelay.reset();drivenDelay.reset();
  tape=p.tape;head=p.head;noise=p.noise;noise.reseed(seed);
  profileAmount=p.amount;profileNoise=p.noiseRms;dcPole=p.dcPole;previousInput=previousOutput=0;
 }
 float process(float x,float in,float drive,float out,float mix,float active,float noiseMix=0.f) noexcept {
  const float inputDriven=x*in;
  const float colored=head.process(os.process(inputDriven,[&](float v){return tape.process(v,profileAmount);}));
  const float driven=drivenDelay.process(inputDriven),aligned=dryDelay.process(x);
  double dc=double(colored)-previousInput+dcPole*previousOutput;
  previousInput=colored;previousOutput=std::abs(dc)<1.e-25?0:dc;
  const float amount=std::clamp(drive/24.f,0.f,1.f);
  const float hiss=noiseMix>0?noise.process(profileNoise*noiseMix):0.f;
  const float wet=(driven+amount*(float(dc)-driven+hiss))*out;
  return aligned+mix*active*(wet-aligned);
 }
};
}
