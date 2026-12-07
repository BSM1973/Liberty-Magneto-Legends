#pragma once
#include <array>
namespace magneto::ui {
struct Rect {int x,y,w,h;int right()const{return x+w;}int bottom()const{return y+h;}};
inline std::array<Rect,6> layout(int w,int h){
auto r=[&](int x,int y,int a,int b){int l=x*w/1568,t=y*h/986;return Rect{l,t,(x+a)*w/1568-l,(y+b)*h/986-t};};
return {r(20,14,1528,89),r(20,111,1528,40),r(20,158,1528,38),r(20,205,1528,655),r(20,869,1528,85),r(20,960,1528,20)};
}
inline Rect slot(Rect r,int i){int c=i%4,k=i/4;int x=c*(r.w+10)/4,y=k*(r.h+10)/2;return {r.x+x,r.y+y,(c+1)*(r.w+10)/4-x-10,(k+1)*(r.h+10)/2-y-10};}
}
