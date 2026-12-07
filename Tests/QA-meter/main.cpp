#include "UI/Meter.h"
#include <iostream>
int main(){using namespace magneto::meter;float x=0,y=0;for(int i=0;i<30;i++)x=follow(x,1,.01);for(int i=0;i<9;i++)y=follow(y,1,1./30);if(std::abs(x-.99f)>.001||std::abs(x-y)>.0001)return 1;if(std::abs(vuDb(std::pow(10.f,-18.f/20.f)))>.0001)return 2;if(std::abs(scale(0)-.7f)>.0001||scale(-60)!=0||scale(5)!=1)return 3;if(std::abs(follow(1,0,.3)-.01f)>.001)return 4;std::cout<<"VU calibration, scale and frame-independent ballistics passed\n";}
