#pragma once
#include "StereoTape.h"
#include "../Rack/Rack.h"
#include <array>
namespace magneto::magnetic {
// Proposed original Liberty coloration recipes, NOT hardware measurements.
// Echo, wire, disc, freeze and damage behavior are not emulated by these recipes.
struct MachineDSPProfile {int formulation;float amount,headGain,headHz,headQ,noiseRms;};
inline constexpr std::array<MachineDSPProfile,10> families{{
 {2,.45f,1.8f,65.f,.8f,.00002f},
 {1,.28f,.8f,55.f,.7f,.00001f},
 {3,.62f,2.4f,85.f,1.f,.00004f},
 {2,.48f,1.6f,95.f,.9f,.00006f},
 {1,.32f,1.1f,75.f,.8f,.00003f},
 {2,.40f,1.5f,100.f,1.f,.00007f},
 {3,.65f,3.f,115.f,1.2f,.00015f},
 {3,.55f,2.2f,125.f,1.1f,.00010f},
 {4,.70f,3.4f,140.f,1.3f,.00020f},
 {4,.80f,4.0f,155.f,1.4f,.00030f}
}};
inline constexpr MachineDSPProfile machineDSP(int id) noexcept {
 if(id<0||id>=80)id=0;
 auto p=families[id/8];const int v=id%8;
 p.amount+=v*.012f;p.headGain+=v*.08f;p.headHz+=v*2.f;p.noiseRms*=1.f+.05f*v;
 return p;
}
inline StereoConfig machineConfig(int id,int factor=1,bool enableNoise=false) noexcept {
 auto p=machineDSP(id);StereoConfig c{};c.formulation=p.formulation;c.factor=factor;c.amount=p.amount;c.headGain=p.headGain;c.headHz=p.headHz;c.headQ=p.headQ;c.noiseRms=enableNoise?p.noiseRms:0;
 return c;
}
}
