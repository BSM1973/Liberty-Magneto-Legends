#include "Modulation/LFO.h"
#include <cmath>
#include <initializer_list>
int main(){using namespace magneto::mod;for(double sr:{44100.,48000.,96000.,192000.}){LFO l;l.reset(sr);for(int i=0;i<int(sr);++i){float x=l.next(1,Shape::sine);if(!std::isfinite(x)||std::abs(x)>1.00001f)return 1;}if(std::abs(l.next(1,Shape::sine))>.0001f)return 2;}for(auto shape:{Shape::sine,Shape::triangle,Shape::square,Shape::saw})for(int i=0;i<1000;i++)if(std::abs(wave(i/1000.,shape))>1.00001f)return 3;if(drive(6,0,1,1)!=6||drive(6,1,0,1)!=6||drive(6,1,-1,1)!=0||drive(22,1,1,1)!=24)return 4;return 0;}