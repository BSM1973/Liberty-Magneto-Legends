#include "Magnetic/MachineDSPProfiles.h"
#include <iostream>
#include <cmath>
#include <array>
#include <initializer_list>
using namespace magneto::magnetic;
int main(){constexpr int N=1024;constexpr double pi=3.14159265358979323846;int cases=0;
 for(int sr:{44100,48000,96000,192000}){
  std::array<std::array<float,N>,80> fingerprints{};
  for(int id=0;id<80;id++){
   auto p=machineDSP(id);if(p.formulation<0||p.formulation>4||p.amount<0||p.amount>1||p.headHz<20||p.headHz>300||p.headGain<0||p.headGain>12||p.noiseRms<0)return 1;
   StereoTape a,b;auto cfg=machineConfig(id);a.prepare(sr,cfg);b.prepare(sr,cfg);
   for(int i=0;i<N;i++){float x=float(.35*std::sin(2*pi*73*i/sr)+.32*std::sin(2*pi*1379*i/sr));auto y=a.process(x,0),z=b.process(x,0);if(y!=z||!std::isfinite(y[0])||y[1]!=0)return 2;fingerprints[id][i]=y[0];}
   ++cases;
  }
  double minDiff=100;for(int a=0;a<80;a++)for(int b=0;b<a;b++){double e=0;for(int i=0;i<N;i++){double d=fingerprints[a][i]-fingerprints[b][i];e+=d*d;}double rms=std::sqrt(e/N);minDiff=std::min(minDiff,rms);if(rms<1.e-6){std::cerr<<"Indistinguishable test outputs "<<a<<" "<<b<<std::endl;return 3;}}
  std::cout<<sr<<" Hz 80 distinct deterministic coloration fingerprints, minimum pair RMS difference "<<minDiff<<std::endl;
 }
 std::cout<<cases<<" machine/rate test cases passed"<<std::endl;return 0;}
