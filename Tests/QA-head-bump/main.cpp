#include "Magnetic/HeadBump.h"
#include <iostream>
#include <cmath>
#include <array>
using magneto::magnetic::HeadBump;
constexpr double pi=3.14159265358979323846;
double response(int sr,double f,double gain){
 HeadBump h;h.prepare(sr,80,gain,1);double input=0,output=0;
 for(int i=0;i<sr*2;i++){float x=float(.1*std::sin(2*pi*f*i/sr)),y=h.process(x);if(!std::isfinite(y))return 1.e9;if(i>=sr){input+=double(x)*x;output+=double(y)*y;}}
 return 10*std::log10(output/input);
}
int main(){
 int n=0;
 for(int sr:{44100,48000,96000,192000}){
  HeadBump h;h.prepare(sr,80,0,1);for(float x:{-2.f,-.5f,0.f,.5f,2.f})if(h.process(x)!=x)return 1;
  for(double gain:{3.,6.,12.}){double peak=response(sr,80,gain),low=response(sr,20,gain),high=response(sr,1000,gain);std::cout<<sr<<" Hz gain "<<gain<<" measured "<<peak<<" dB, 20 Hz "<<low<<" dB, 1 kHz "<<high<<" dB\n";if(std::abs(peak-gain)>.05||low>=peak||std::abs(high)>.2)return 2;++n;}
  HeadBump a,b;a.prepare(sr,80,12,3);b.prepare(sr,80,12,3);a.process(1);for(int i=0;i<sr;i++){float y=a.process(0);if(!std::isfinite(y)||b.process(0)!=0)return 3;if(i==sr-1&&std::abs(y)>1.e-6)return 4;}a.reset();if(a.process(0)!=0)return 5;
 }
 std::cout<<n<<" frequency response cases passed; zero-gain identity and channel independence passed\n";return 0;
}
