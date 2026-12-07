#include "Rack/VisualProfile.h"
#include <iostream>
#include <set>
#include <tuple>
#include <cmath>
int main(){
 using namespace magneto::rack;
 std::set<std::tuple<int,int,int,int>> geometry;
 for(int i=0;i<80;i++){
  const auto a=artwork(i);const auto p=profile(i);
  if(!std::isfinite(a.reelScale)||a.reelScale<.9f||a.reelScale>1.1f||
     a.spacing<.2f||a.spacing>.3f||a.headWidth<.18f||a.headWidth>.3f||
     a.guides<2||a.guides>4||p.category!=i/8)return 1;
  const float radius=.185f*a.reelScale;
  if(radius>=a.spacing||a.spacing+radius>=.5f)return 2;
  geometry.emplace(int(std::lround(a.reelScale*1000)),int(std::lround(a.spacing*1000)),int(std::lround(a.headWidth*1000)),a.guides);
 }
 if(geometry.size()!=80){std::cerr<<"Duplicate geometry profiles: "<<geometry.size()<<"/80\n";return 3;}
 std::cout<<"80 distinct geometry profiles; horizontal reel clearance verified\n";
 return 0;
}
