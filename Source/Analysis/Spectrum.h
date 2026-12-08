#pragma once
#include <array>
#include <atomic>
#include <complex>
#include <cmath>
#include <algorithm>
namespace magneto::analysis {
constexpr int N=1024;
constexpr double pi=3.14159265358979323846;
using Frame=std::array<float,N>;
using Bins=std::array<float,N/2+1>;
inline Bins spectrum(const Frame& x){
 std::array<std::complex<double>,N> a{};double sum=0;
 for(int i=0;i<N;i++){double w=.5-.5*std::cos(2*pi*i/(N-1));a[i]=x[i]*w;sum+=w;}
 for(unsigned i=1,j=0;i<N;i++){unsigned bit=N>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)std::swap(a[i],a[j]);}
 for(int len=2;len<=N;len*=2){auto root=std::polar(1.,-2*pi/len);for(int i=0;i<N;i+=len){std::complex<double> w(1,0);for(int j=0;j<len/2;j++){auto u=a[i+j],v=a[i+j+len/2]*w;a[i+j]=u+v;a[i+j+len/2]=u-v;w*=root;}}}
 Bins out{};for(int i=0;i<=N/2;i++)out[i]=float(std::abs(a[i])*(i==0||i==N/2?1.:2.)/sum);return out;
}
// Single audio writer, message-thread reader. No allocation, locks or FFT on audio thread.
class Capture {
 Frame staging{};int used=0;std::array<std::atomic<float>,N> published{};std::atomic<unsigned> generation{0};
public:
 void reset() noexcept {used=0;generation.fetch_add(1);for(auto& x:published)x.store(0);generation.fetch_add(1);}
 void push(float sample) noexcept {staging[size_t(used++)]=sample;if(used==N){generation.fetch_add(1);for(int i=0;i<N;i++)published[i].store(staging[i]);generation.fetch_add(1);used=0;}}
 bool snapshot(Frame& out) const noexcept {auto g=generation.load();if(g&1)return false;for(int i=0;i<N;i++)out[i]=published[i].load();return g==generation.load();}
};
inline float delta(float processed,float dry,float amount) noexcept {return processed-amount*dry;}
}
