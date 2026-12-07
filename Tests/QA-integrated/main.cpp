#include "UI/Geometry.h"
#include "Rack/Stage.h"
#include "Rack/VisualProfile.h"
#include <iostream>
#include <cmath>
#include <utility>
#include <algorithm>
static bool near(float a,float b){return std::isfinite(a)&&std::abs(a-b)<1e-5f;}
int main(){
using namespace magneto;
for(auto z:{std::pair<int,int>{1568,986},{1280,800},{960,600},{1920,1200}}){
 auto l=ui::layout(z.first,z.second);
 for(int i=1;i<6;i++)if(l[i-1].bottom()>l[i].y)return 1;
 for(int i=0;i<8;i++){auto a=ui::slot(l[3],i);int w=a.w-14,h=a.h-14;
 int top=std::max(24,int(a.h*.12f)),bottom=std::max(20,int(a.h*.10f)),controls=std::max(56,int(a.h*.25f));
 if(w<100||h-top-bottom-controls<20||a.right()>l[3].right()||a.bottom()>l[3].bottom())return 2;
 int meter=int(w*.4f),kw=(w-meter)/4;if(kw<20)return 3;
 for(int j=0;j<i;j++){auto b=ui::slot(l[3],j);if(a.x<b.right()&&a.right()>b.x&&a.y<b.bottom()&&a.bottom()>b.y)return 4;}
 }}
 for(float x:{-1.f,-.2f,0.f,.2f,1.f}){
 if(!near(rack::processStage(x,1,0,1,1,1),x))return 5;
 if(!near(rack::processStage(x,4,24,2,1,0),x))return 6;
 if(!near(rack::processStage(x,4,24,2,0,1),x))return 7;
 if(!near(rack::processStage(x,2,0,.5f,1,1),x))return 8;
 if(!near(rack::processStage(x,2,0,1,.5f,1),1.5f*x))return 9;
 if(!near(rack::processStage(x,1,24,1,1,1),std::tanh(x)))return 10;
 float y=x;for(int j=0;j<8;j++)y=rack::processStage(y,1,0,1,1,1);
 if(!near(y,x))return 11;
 }
 for(int i=0;i<80;i++)if(rack::profile(i).category!=i/8)return 12;
 std::cout<<"Rack geometry, stage transparency, bypass, mix and visual profile checks passed\n";
 return 0;
}
