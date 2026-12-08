#include "Rack/Master.h"
#include <cmath>
#include <iostream>
int main(){using namespace magneto::rack;auto near=[](float a,float b){return std::abs(a-b)<1.e-6f;};if(!near(routeBlend(.8f,.2f,.4f,0),.8f)||!near(routeBlend(.8f,.2f,.4f,1),.3f)||!near(routeBlend(.8f,.2f,.4f,.5f),.55f))return 1;for(float x:{-2.f,-1.f,-.3f,0.f,.3f,1.f,2.f}){if(!near(sampleProtect(x,0),x)||!near(sampleProtect(x,1),std::clamp(x,-1.f,1.f)))return 2;}if(!near(advancedRoute(.8f,.2f,.4f,.1f,1,-1,0),.2f)||!near(advancedRoute(.8f,.2f,.4f,.1f,1,1,0),.4f)||!near(advancedRoute(.8f,.2f,.4f,.1f,1,0,1),.1f)||!near(advancedRoute(.8f,.2f,.4f,.1f,0,0,0),.8f))return 3;std::cout<<"Routing crossfade and sample peak protection passed\n";}
