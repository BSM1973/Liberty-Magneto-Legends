#include "Magnetic/BiasExperiment.h"
#include <cmath>
#include <iostream>
using namespace magneto::magnetic;
int main(){
 constexpr double pi=3.14159265358979323846;
 for(int sr:{44100,48000,96000,192000}){
  BiasExperiment unbiased,biased,duplicate;Hysteresis reference;
  double difference=0,energy=0;int n=sr/20;
  for(int i=0;i<n;++i){float x=float(.35*std::sin(2*pi*1000*i/sr));float r=reference.process(x),a=unbiased.process(x,0),b=biased.process(x,.3f),d=duplicate.process(x,.3f);if(a!=r||!std::isfinite(b)||std::abs(b)>1.00001f||b!=d)return 1;difference+=(b-a)*(b-a);energy+=double(a)*a;}
  if(difference<1.e-6||energy<=0)return 2;
  biased.reset();duplicate.reset();if(biased.process(.2f,.3f)!=duplicate.process(.2f,.3f))return 3;
  std::cout<<sr<<" Hz bias experiment difference RMS "<<std::sqrt(difference/n)<<"\n";
 }
 std::cout<<"Four carrier-excitation cases passed; zero-bias identity with reference hysteresis and deterministic reset passed\n";return 0;
}
