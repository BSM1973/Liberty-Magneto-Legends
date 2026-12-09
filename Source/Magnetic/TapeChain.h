#pragma once
#include "TapeFormulation.h"
#include "TapeNoise.h"
#include "HeadBump.h"
#include "WowFlutter.h"
#include <cstdint>
namespace magneto::magnetic {
// Offline candidate: one independent channel/path. Fixed configuration in prepare.
// Bias is deliberately omitted until its field mapping is reconciled with formulation.
struct ChainConfig {int formulation=2;float amount=0,headGain=0,headHz=80,headQ=1,noiseRms=0,wowMs=0,flutterMs=0;bool delayEnabled=false;};
class TapeChain {
 TapeFormulation tape;TapeNoise noise;HeadBump head;WowFlutter delay;ChainConfig cfg{};
public:
 void prepare(double sr,ChainConfig c,uint32_t seed){cfg=c;tape.prepare(c.formulation);noise.prepare(sr,seed);head.prepare(sr,c.headHz,c.headGain,c.headQ);delay.prepare(sr);}
 void reset() noexcept {tape.reset();noise.reset();head.reset();delay.reset();}
 float process(float x) noexcept {float y=head.process(tape.process(x,cfg.amount));y+=noise.process(cfg.noiseRms);return cfg.delayEnabled?delay.process(y,cfg.wowMs,cfg.flutterMs):y;}
};
}
