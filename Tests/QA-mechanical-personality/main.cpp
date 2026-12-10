#include "Magnetic/AlignedWowFlutter.h"
#include <iostream>
#include <cmath>
using namespace magneto::magnetic;
int main(){
 int cases=0;
 for(int speed=0;speed<7;speed++)for(int id=0;id<80;id++){
  auto p=mechanicalProfile(id,speed);
  if(p.wowMs<=0||p.wowMs>2||p.flutterMs<=0||p.flutterMs>.5||p.wowHz<.05||p.wowHz>5||p.flutterHz<1||p.flutterHz>30)return 1;
  for(int j=0;j<id;j++){auto q=mechanicalProfile(j,speed);if(p.wowMs==q.wowMs&&p.flutterMs==q.flutterMs&&p.wowHz==q.wowHz&&p.flutterHz==q.flutterHz)return 2;}
  ++cases;
 }
 MechanicalAccumulator a;auto z=a.result();if(z.wowMs!=0||z.flutterMs!=0)return 3;
 auto p=mechanicalProfile(79,0);a.add(p,.25);auto q=a.result();if(std::abs(q.wowMs-p.wowMs*.25)>1.e-12)return 4;
 for(double sr:{44100.,48000.,96000.,192000.}){
  AlignedWowFlutter w;w.prepare(sr,.35,.08,1,true);
  for(int i=0;i<4096;i++){auto y=w.processProfile(i==0?1.f:0.f,0.f,0,p);if(y[0]!=(i==w.latency()?1.f:0.f)||y[1]!=0)return 5;}
 }
 std::cout<<cases<<" distinct model/speed parameter cases, weighted depths and exact dry latency passed\n";
}
