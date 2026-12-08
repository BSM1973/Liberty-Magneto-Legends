#pragma once
#include <array>
namespace magneto::magnetic {
enum class Parameter {bias,overbias,headBump,wow,flutter,azimuth,crosstalk,hiss,wear,calibration};
struct Descriptor {Parameter key;const char* id;float minimum,maximum,initial;const char* unit;};
inline constexpr std::array<Descriptor,10> descriptors{{
{Parameter::bias,"bias",-100,100,0,"%"},
{Parameter::overbias,"overbias",0,100,0,"%"},
{Parameter::headBump,"head_bump",0,12,0,"dB"},
{Parameter::wow,"wow",0,3,0,"%"},
{Parameter::flutter,"flutter",0,1,0,"%"},
{Parameter::azimuth,"azimuth",-10,10,0,"deg"},
{Parameter::crosstalk,"crosstalk",-100,-20,-100,"dB"},
{Parameter::hiss,"hiss",-120,-30,-120,"dBFS"},
{Parameter::wear,"wear",0,100,0,"%"},
{Parameter::calibration,"calibration",-12,12,0,"dB"}
}};
struct Configuration {std::array<float,10> values{};int formulation=0,width=0,equalisation=0;};
inline constexpr Configuration defaults(){Configuration c{};for(unsigned i=0;i<descriptors.size();++i)c.values[i]=descriptors[i].initial;return c;}
}
