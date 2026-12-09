#include "Magnetic/AlignedRack.h"
#include "Magnetic/MachineDSPProfiles.h"
#include <iostream>
#include <cstdlib>
#include <new>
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
int main(){constexpr double pi=3.14159265358979323846;int cases=0;unsigned long long frames=0;
 for(int sr:{44100,48000,96000,192000})for(bool par:{false,true})for(int family=0;family<10;family++){
  std::array<StereoConfig,8> cfg{};const int factors[]={1,2,4,8,16,1,2,4};
  for(int j=0;j<8;j++)cfg[j]=machineConfig(family*8+j,factors[j],false);
  AlignedRack a,b;a.prepare(sr,cfg,par,.35f,.7f);b.prepare(sr,cfg,par,.35f,.7f);
  if(a.latency()!=(par?144:288))return 1;
  allocations=0;track=true;bool valid=true;double energy=0;
  for(int i=0;i<2048;i++){float x=float(.35*std::sin(2*pi*73*i/sr)+.32*std::sin(2*pi*1379*i/sr));auto y=a.process(x,0),z=b.process(x,0);if(y!=z||!std::isfinite(y[0])||y[1]!=0){valid=false;break;}energy+=double(y[0])*y[0];}
  a.reset();b.reset();track=false;if(!valid||energy<.001||allocations)return 2;
  frames+=2048;++cases;
 }
 std::cout<<"PROFILED_RACK cases="<<cases<<" frames_per_instance="<<frames<<" tracked_new_calls=0"<<std::endl;return 0;}
