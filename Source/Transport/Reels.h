#pragma once
#include <cmath>
#include <algorithm>
namespace magneto::transport {
enum class Mode{stop,play,pause,rewind,fastForward};
struct Frame{double supply,takeup,a,b,position,velocity;};
class Reels{static constexpr double core=.035,full=.133,pi=3.141592653589793,area=full*full-core*core,length=pi*area/.000035;
double p=.25,v=0,a=0,b=0,ips=15;Mode m=Mode::stop;
public:
void speed(double x){if(std::isfinite(x))ips=std::clamp(x,.9375,60.);}
void mode(Mode x){m=x;}
void seek(double x){if(std::isfinite(x)){p=std::clamp(x,0.,1.);v=0;}}
Frame frame()const{return {std::sqrt(core*core+(1-p)*area),std::sqrt(core*core+p*area),a,b,p,v};}
void advance(double dt){if(!std::isfinite(dt)||dt<=0)return;dt=std::min(dt,.1);double target=ips*.0254*(m==Mode::play?1:m==Mode::rewind?-6:m==Mode::fastForward?6:0);if((p>=1&&target>0)||(p<=0&&target<0))target=0;v+=(target-v)*(1-std::exp(-dt/.18));if(target==0&&std::abs(v)<1e-9)v=0;auto old=frame();double next=std::clamp(p+v*dt/length,0.,1.),dist=(next-p)*length;p=next;auto now=frame();a=std::remainder(a+dist/((old.supply+now.supply)*.5),2*pi);b=std::remainder(b+dist/((old.takeup+now.takeup)*.5),2*pi);if((p>=1&&v>0)||(p<=0&&v<0))v=0;}
};
}
