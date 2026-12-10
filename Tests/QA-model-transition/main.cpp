#include "Magnetic/ModelTransition.h"
#include <iostream>
#include <cmath>
using namespace magneto::magnetic;
int main(){
 int cases=0;
 for(double sr:{44100.,48000.,96000.,192000.})for(int id=0;id<80;id++){
  const int dest=(id+37)%80,latest=(id+19)%80;
  ModelTransition m;ExperimentalStage old,next,last;
  m.prepare(sr,id);old.prepare(sr,id);next.prepare(sr,dest);last.prepare(sr,latest);
  const int n=m.transitionSamples();
  auto x=[](int i){return float(.32*std::sin(.037*i)+.1*std::sin(.19*i));};
  auto stage=[](auto& s,float v){return s.process(v,1,18,1,1,1,0);};
  for(int i=0;i<256;i++)if(stage(m,x(i))!=stage(old,x(i)))return 1;
  m.request(dest);
  for(int i=0;i<n;i++){
   if(i==n/3)m.request((latest+1)%80);
   if(i==n/2)m.request(latest);
   float v=x(i+256),a=stage(old,v),b=stage(next,v),y=stage(m,v);
   float t=float(i)/float(n-1),w=t*t*(3-2*t),expected=i==0?a:i==n-1?b:a+w*(b-a);
   if(!std::isfinite(y)||std::abs(y-expected)>1.e-7f)return 2;
  }
  if(m.activeModel()!=dest||m.transitioning())return 3;
  for(int i=0;i<n;i++){
   float v=x(i+256+n),a=stage(next,v),b=stage(last,v),y=stage(m,v);
   float t=float(i)/float(n-1),w=t*t*(3-2*t),expected=i==0?a:i==n-1?b:a+w*(b-a);
   if(!std::isfinite(y)||std::abs(y-expected)>1.e-7f)return 4;
  }
  if(m.activeModel()!=latest||m.transitioning())return 5;
  for(int i=0;i<128;i++){float v=x(i+256+2*n);if(stage(m,v)!=stage(last,v))return 6;}
  ++cases;
 }
 std::cout<<cases<<" model transition cases, exact endpoints, queued latest request and state continuity passed\n";
}
