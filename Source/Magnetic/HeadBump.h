#pragma once
#include <algorithm>
#include <cmath>
namespace magneto::magnetic {
// Experimental peaking EQ approximation, not a measured tape-head transfer function.
// Configure outside the audio loop. One instance per channel and independent path.
class HeadBump {
 double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;
 bool neutral=true;
public:
 void reset() noexcept {z1=z2=0;}
 void prepare(double sr,double hz,double gain,double q) noexcept {
  if(!std::isfinite(sr)||sr<8000)sr=48000;
  hz=std::clamp(std::isfinite(hz)?hz:80.,20.,std::min(300.,sr*.45));
  gain=std::clamp(std::isfinite(gain)?gain:0.,0.,12.);
  q=std::clamp(std::isfinite(q)?q:1.,.35,3.);
  neutral=gain==0;reset();
  if(neutral){b0=1;b1=b2=a1=a2=0;return;}
  const double A=std::pow(10.,gain/40.),w=6.283185307179586*hz/sr,alpha=std::sin(w)/(2*q),c=std::cos(w),a0=1+alpha/A;
  b0=(1+alpha*A)/a0;b1=-2*c/a0;b2=(1-alpha*A)/a0;a1=-2*c/a0;a2=(1-alpha/A)/a0;
 }
 float process(float x) noexcept {
  if(!std::isfinite(x))return 0;
  if(neutral)return x;
  double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;
  if(std::abs(z1)<1.e-25)z1=0;if(std::abs(z2)<1.e-25)z2=0;
  return float(y);
 }
};
}
