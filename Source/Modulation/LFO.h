#pragma once
#include <cmath>
#include <algorithm>
namespace magneto::mod {
enum class Shape {sine,triangle,square,saw};
inline float wave(double phase,Shape shape) noexcept {phase-=std::floor(phase);switch(shape){case Shape::triangle:return float(1-4*std::abs(phase-.5));case Shape::square:return phase<.5?1.f:-1.f;case Shape::saw:return float(2*phase-1);default:return float(std::sin(phase*6.283185307179586));}}
struct LFO {double phase=0,rate=48000;void reset(double sr) noexcept{rate=sr>0?sr:48000;phase=0;}float next(float hz,Shape shape) noexcept{float v=wave(phase,shape);phase+=std::clamp(double(hz),.01,20.)/rate;phase-=std::floor(phase);return v;}};
inline float drive(float base,float depth,float route,float value) noexcept{return std::clamp(base+12.f*std::clamp(depth,0.f,1.f)*std::clamp(route,-1.f,1.f)*value,0.f,24.f);}
}
