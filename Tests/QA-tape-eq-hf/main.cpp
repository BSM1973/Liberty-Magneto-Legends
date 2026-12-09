#include "Magnetic/TapeHFEqualizer.h"
#include <iostream>
#include <cmath>
#include <initializer_list>
using namespace magneto::magnetic;
constexpr double pi=3.14159265358979323846;
int main(){int cases=0;
 for(int sr:{44100,48000,96000,192000})for(auto a:{HFStandard::nab,HFStandard::iec15,HFStandard::iec7})for(auto b:{HFStandard::nab,HFStandard::iec15,HFStandard::iec7}){
  TapeHFEqualizer eq,inv;eq.prepare(sr,a,b);inv.prepare(sr,b,a);
  if(a==b)for(float x:{-2.f,-.3f,0.f,.3f,2.f})if(eq.process(x)!=x)return 1;
  for(double f:{100.,1000.,5000.,10000.}){eq.reset();inv.reset();double in=0,out=0,err=0;int n=sr/10;
   for(int i=0;i<2*n;i++){float x=float(.2*std::sin(2*pi*f*i/sr)),y=eq.process(x),z=inv.process(y);if(!std::isfinite(y)||!std::isfinite(z))return 2;if(i>=n){in+=double(x)*x;out+=double(y)*y;err+=(z-x)*(z-x);}}
   double omega=2*sr*std::tan(pi*f/sr),p=omega*hfTau(b),q=omega*hfTau(a);
   double expected=10*std::log10((1+q*q)/(1+p*p)),measured=10*std::log10(out/in);
   if(std::abs(expected-measured)>.03||std::sqrt(err/n)>1.e-6)return 3;++cases;
  }
 }
 std::cout<<cases<<" HF conversion response cases, inverse cascade and identity passed\n";return 0;}
