#include "Magnetic/Hysteresis.h"
#include <array>
#include <cmath>
#include <iostream>
#include <algorithm>
using magneto::magnetic::Hysteresis;
constexpr double pi=3.14159265358979323846;
static float ramp(Hysteresis& h,float from,float to){float y=0;for(int n=0;n<=1000;++n)y=h.process(from+(to-from)*float(n)/1000.f);return y;}
int main(){
 Hysteresis h;h.process(-1.f);float upper=ramp(h,-1.f,.7f);float lower=ramp(h,.7f,-.2f);
 float inner=ramp(h,-.2f,.4f);float revisit=ramp(h,.4f,-.2f);
 if(std::abs(revisit-lower)>1.e-6f)return 1;
 if(std::abs(ramp(h,-.2f,.4f)-inner)>1.e-6f)return 2;
 if(std::abs(ramp(h,.4f,.7f)-upper)>1.e-6f)return 3;
 // Compare major and repeated minor loop areas on settled trajectories.
 auto area=[](float amp){
  Hysteresis m;m.process(-amp);double result=0;
  for(int cycle=0;cycle<3;++cycle){result=0;float x0=-amp,y0=m.process(x0);for(int leg=0;leg<2;++leg)for(int n=1;n<=2048;++n){float x=(leg==0?-amp:amp)+(leg==0?2*amp:-2*amp)*float(n)/2048.f;float y=m.process(x);result+=.5*double(y+y0)*double(x-x0);x0=x;y0=y;}}
  return std::abs(result);
 };
 double previous=0;
 for(float amp:{.1f,.25f,.5f,.75f,1.f}){double a=area(amp);if(!std::isfinite(a)||a<=previous)return 4;previous=a;std::cout<<"Loop amplitude "<<amp<<" area "<<a<<"\n";}
 // Coherent single-tone measurement. Harmonic estimates, not an aliasing certificate.
 for(int fs:{44100,48000,96000,192000}){
  Hysteresis m;const int n=fs/10;const double f=1000.;std::array<double,8> re{},im{};
  for(int i=0;i<2*n;++i){
   const double phase=2*pi*f*i/fs;float y=m.process(float(.8*std::sin(phase)));
   if(i<n)continue;
   for(int k=0;k<8;++k){re[k]+=y*std::cos(k*phase);im[k]+=y*std::sin(k*phase);}
  }
  std::array<double,8> mag{};for(int k=0;k<8;++k)mag[k]=std::hypot(re[k],im[k])*(k?2.:1.)/n;
  if(!std::isfinite(mag[1])||mag[1]<.1||mag[1]>1||mag[3]<.0001)return 5;
  if(mag[0]>.005||mag[2]>.005||mag[4]>.005||mag[6]>.005)return 6;
  double thd=0;for(int k=2;k<8;++k)thd+=mag[k]*mag[k];thd=100*std::sqrt(thd)/mag[1];
  std::cout<<fs<<" Hz fundamental "<<mag[1]<<" H3 "<<mag[3]<<" H5 "<<mag[5]<<" partial THD H2-H7 (%) "<<thd<<"\n";
 }
 std::cout<<"Nested loop return points and coherent harmonic measurements passed\n";return 0;
}
