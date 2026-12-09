#include "Magnetic/TapeRack.h"
#include <cstdlib>
#include <new>
#include <iostream>
#include <cmath>
#include <initializer_list>
static bool track=false;static unsigned long long allocations=0;
void* operator new(std::size_t n){if(track)++allocations;if(auto p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void* operator new[](std::size_t n){return ::operator new(n);}
void operator delete(void* p) noexcept{std::free(p);}
void operator delete[](void* p) noexcept{std::free(p);}
void operator delete(void* p,std::size_t) noexcept{std::free(p);}
void operator delete[](void* p,std::size_t) noexcept{std::free(p);}
using namespace magneto::magnetic;
int main(){constexpr double pi=3.14159265358979323846;unsigned long long samples=0;
 for(int sr:{44100,48000,96000,192000}){
  TapeRack a,b;std::array<ChainConfig,8> cfg{};a.prepare(sr,cfg);
  for(float x:{-2.f,-.5f,0.f,.5f,2.f}){auto y=a.process(x,-x);if(y[0]!=x||y[1]!=-x)return 1;}
  for(int j=0;j<8;j++){cfg[j].formulation=j%5;cfg[j].amount=.3f;cfg[j].headGain=.5f;cfg[j].noiseRms=.00001f;cfg[j].delayEnabled=true;cfg[j].wowMs=.2f;cfg[j].flutterMs=.05f;}
  a.prepare(sr,cfg);b.prepare(sr,cfg);
  allocations=0;track=true;bool valid=true;double energy=0;
  for(int i=0;i<sr/2;i++){float x=float(.35*std::sin(2*pi*440*i/sr)),r=float(.2*std::sin(2*pi*660*i/sr));auto y=a.process(x,r),z=b.process(x,r);if(y!=z||!std::isfinite(y[0])||!std::isfinite(y[1])){valid=false;break;}energy+=double(y[0])*y[0];}
  a.reset();b.reset();track=false;if(!valid||energy<.001||allocations)return 2;
  samples+=sr/2;std::cout<<"RACK_MEMORY rate="<<sr<<" tracked_new_calls="<<allocations<<" stereo_frames="<<sr/2<<std::endl;
 }
 std::cout<<"Eight-slot research rack: "<<samples<<" stereo frames, deterministic, zero tracked C++ new allocations\n";return 0;}
