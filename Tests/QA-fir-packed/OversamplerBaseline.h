#pragma once
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstddef>
namespace magneto::magnetic {
// Experimental windowed-sinc resampler, 48 base-rate sample total group delay.
// prepare allocates; process/reset do not. One instance per channel/path.
class OversamplerBaseline {
 static constexpr double pi=3.14159265358979323846;
 static constexpr int span=48;
 int factor=1;std::vector<double> fir,down;
 std::array<double,2*(span+1)> up{};std::size_t upPos=0,downPos=0;
public:
 void prepare(int f){factor=(f==2||f==4||f==8||f==16)?f:1;int length=span*factor+1;fir.assign(length,0);down.assign(2*length,0);
  const double fc=.45/factor;double sum=0;
  for(int k=0;k<length;k++){double n=k-(length-1)*.5;double h=n==0?2*fc:std::sin(2*pi*fc*n)/(pi*n);double win=.42-.5*std::cos(2*pi*k/(length-1))+.08*std::cos(4*pi*k/(length-1));fir[k]=h*win;sum+=fir[k];}
  for(auto& h:fir)h/=sum;reset();
 }
 void reset() noexcept{up.fill(0);std::fill(down.begin(),down.end(),0);upPos=downPos=0;}
 int latency() const noexcept{return factor==1?0:span;}
 template<class Nonlinearity> float process(float x,Nonlinearity&& nonlinear) noexcept{
  if(factor==1||fir.empty())return nonlinear(x);
  constexpr std::size_t upLength=span+1;const std::size_t downLength=fir.size();
  up[upPos]=up[upPos+upLength]=x;const double* u=up.data()+upPos+upLength;double result=0;
  for(int p=0;p<factor;p++){
   double y=0;std::size_t k=0;
   for(std::size_t j=p;j<fir.size();j+=factor,++k)y+=fir[j]*u[-static_cast<std::ptrdiff_t>(k)];
   down[downPos]=down[downPos+downLength]=nonlinear(float(y*factor));
   if(p==0){const double* d=down.data()+downPos+downLength;for(std::size_t j=0;j<downLength;j++)result+=fir[j]*d[-static_cast<std::ptrdiff_t>(j)];}
   if(++downPos==downLength)downPos=0;
  }
  if(++upPos==upLength)upPos=0;return float(result);
 }
};
}
