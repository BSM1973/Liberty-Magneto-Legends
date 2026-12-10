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
 struct Bank{std::array<std::atomic<float>,N> samples{};std::atomic<unsigned> generation{0};};
 std::array<Bank,2> banks{};int used=0;unsigned writing=1;std::atomic<unsigned> published{0};
public:
 // Reset must be called outside concurrent audio writes, as before.
 void reset() noexcept {
  used=0;writing=1;
  for(auto& bank:banks){const unsigned odd=bank.generation.load()|1u;bank.generation.store(odd);for(auto& x:bank.samples)x.store(0);bank.generation.store(odd+1u);}
  published.store(0);
 }
 void push(float sample) noexcept {
  auto& bank=banks[writing];
  if(used==0)bank.generation.fetch_add(1);
  bank.samples[size_t(used++)].store(sample);
  if(used==N){bank.generation.fetch_add(1);published.store(writing);writing=1u-writing;used=0;}
 }
 bool snapshot(Frame& out) const noexcept {
  const auto index=published.load();const auto& bank=banks[index];const auto g=bank.generation.load();
  if(g&1)return false;
  for(int i=0;i<N;i++)out[i]=bank.samples[size_t(i)].load();
  return g==bank.generation.load()&&index==published.load();
 }
};
inline float delta(float processed,float dry,float amount) noexcept {return processed-amount*dry;}
}
