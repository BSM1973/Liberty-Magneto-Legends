#include "Magnetic/Hysteresis.h"
#include <iostream>
#include <limits>
#include <cmath>
#include <vector>
#include <array>
using magneto::magnetic::Hysteresis;
static int fail(int code,const char* why){std::cerr<<why<<"\n";return code;}
int main(){
 Hysteresis up,down;
 for(int i=0;i<=1000;++i){float x=float(i)/1000;float a=up.process(x),b=down.process(-x);if(std::abs(a+b)>1.e-6f)return fail(1,"odd symmetry");}
 if(std::abs(up.process(1)-1)>1.e-6f||std::abs(down.process(-1)+1)>1.e-6f)return fail(2,"normalised saturation");
 for(int i=1000;i>=0;--i){up.process(float(i)/1000);down.process(-float(i)/1000);}
 float positive=up.process(0),negative=down.process(0);
 if(!(positive>.05f&&negative<-.05f&&std::abs(positive+negative)<1.e-6f))return fail(3,"remanence");
 for(int i=0;i<1000;++i)if(up.process(0)!=positive)return fail(4,"held-input memory");
 if(up.process(std::numeric_limits<float>::quiet_NaN())!=positive||up.process(std::numeric_limits<float>::infinity())!=positive)return fail(5,"nonfinite input");
 up.reset();if(up.process(0)!=0)return fail(6,"reset");
 Hysteresis a,b;float prev=0;std::vector<float> signal;for(int i=0;i<8192;++i)signal.push_back(.88f*std::sin(float(i)*.041f));
 std::vector<float> expected;for(float x:signal){float y=a.process(x);if(!std::isfinite(y)||std::abs(y)>1.f)return fail(7,"finite bounded output");expected.push_back(y);}
 for(std::size_t start=0;start<signal.size();start+=37)for(std::size_t j=start;j<std::min(signal.size(),start+37);++j)if(b.process(signal[j])!=expected[j])return fail(8,"block partition invariance");
 Hysteresis dry;for(float x:signal)if(dry.process(x,0)!=x)return fail(9,"neutral strength");
 Hysteresis one,two;for(float x:signal)one.process(x);if(two.process(0)!=0)return fail(10,"independent channel state");
 // Major-loop area for a slow triangular cycle, sampled at four rates.
 double reference=0;
 for(int fs:{44100,48000,96000,192000}){
  Hysteresis h;h.process(-1);double area=0;float x0=-1,y0=h.process(x0);
  int steps=fs/100;
  for(int leg=0;leg<2;++leg)for(int n=1;n<=steps;++n){float x=leg==0?-1.f+2.f*n/steps:1.f-2.f*n/steps;float y=h.process(x);area+=.5*double(y+y0)*double(x-x0);x0=x;y0=y;}
  double magnitude=std::abs(area);if(!(magnitude>.10&&magnitude<3.0))return fail(11,"nonzero bounded loop area");
  if(reference==0)reference=magnitude;else if(std::abs(magnitude-reference)>0.002)return fail(12,"sampled loop convergence");
  std::cout<<fs<<" Hz loop area "<<magnitude<<"\n";
 }
 std::cout<<"12 hysteresis checks passed; prototype only\n";return 0;
}
