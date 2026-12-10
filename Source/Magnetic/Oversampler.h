#pragma once
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstddef>
#if defined(__aarch64__) && defined(__ARM_NEON)
#include <arm_neon.h>
#elif defined(__SSE2__) || defined(_M_X64)
#include <emmintrin.h>
#endif
namespace magneto::magnetic {
// Same windowed-sinc coefficients and 48-sample group delay.
// Contiguous reversed phase taps and four independent dot accumulators.
class Oversampler {
 static constexpr double pi=3.14159265358979323846;
 static constexpr int span=48;
 int factor=1;std::vector<double> fir,down,decimation;
 bool foldDecimation=false;
 std::array<std::array<double,span+1>,16> phase{};
 std::array<double,2*(span+1)> up{};std::size_t upPos=0,downPos=0;
 static double dot(const double* x,const double* h,std::size_t n) noexcept{
  std::size_t k=0;
#if defined(__aarch64__) && defined(__ARM_NEON)
  float64x2_t ab=vdupq_n_f64(0.),cd=vdupq_n_f64(0.);
  for(;k+3<n;k+=4){ab=vaddq_f64(ab,vmulq_f64(vld1q_f64(x+k),vld1q_f64(h+k)));cd=vaddq_f64(cd,vmulq_f64(vld1q_f64(x+k+2),vld1q_f64(h+k+2)));}
  double sum=vaddvq_f64(ab)+vaddvq_f64(cd);
#elif defined(__SSE2__) || defined(_M_X64)
  __m128d ab=_mm_setzero_pd(),cd=_mm_setzero_pd();
  for(;k+3<n;k+=4){ab=_mm_add_pd(ab,_mm_mul_pd(_mm_loadu_pd(x+k),_mm_loadu_pd(h+k)));cd=_mm_add_pd(cd,_mm_mul_pd(_mm_loadu_pd(x+k+2),_mm_loadu_pd(h+k+2)));}
  double sum=_mm_cvtsd_f64(ab)+_mm_cvtsd_f64(_mm_unpackhi_pd(ab,ab));sum+=_mm_cvtsd_f64(cd)+_mm_cvtsd_f64(_mm_unpackhi_pd(cd,cd));
#else
  double a=0,b=0,c=0,d=0;
  for(;k+3<n;k+=4){a+=x[k]*h[k];b+=x[k+1]*h[k+1];c+=x[k+2]*h[k+2];d+=x[k+3]*h[k+3];}
  double sum=(a+b)+(c+d);
#endif
  for(;k<n;k++)sum+=x[k]*h[k];
  return sum;
 }
 // Fold symmetric decimation pairs; upsampling and nonlinear state are unchanged.
 static double symmetricDot(const double* x,const double* h,std::size_t n) noexcept{
  const std::size_t half=n/2;std::size_t k=0;
#if defined(__aarch64__) && defined(__ARM_NEON)
  float64x2_t ab=vdupq_n_f64(0.),cd=vdupq_n_f64(0.);
  for(;k+3<half;k+=4){
   auto right0=vld1q_f64(x+n-k-2),right1=vld1q_f64(x+n-k-4);
   right0=vextq_f64(right0,right0,1);right1=vextq_f64(right1,right1,1);
   ab=vaddq_f64(ab,vmulq_f64(vaddq_f64(vld1q_f64(x+k),right0),vld1q_f64(h+k)));
   cd=vaddq_f64(cd,vmulq_f64(vaddq_f64(vld1q_f64(x+k+2),right1),vld1q_f64(h+k+2)));
  }
  double sum=vaddvq_f64(ab)+vaddvq_f64(cd);
#elif defined(__SSE2__) || defined(_M_X64)
  __m128d ab=_mm_setzero_pd(),cd=_mm_setzero_pd();
  for(;k+3<half;k+=4){
   auto right0=_mm_loadu_pd(x+n-k-2),right1=_mm_loadu_pd(x+n-k-4);
   right0=_mm_shuffle_pd(right0,right0,1);right1=_mm_shuffle_pd(right1,right1,1);
   ab=_mm_add_pd(ab,_mm_mul_pd(_mm_add_pd(_mm_loadu_pd(x+k),right0),_mm_loadu_pd(h+k)));
   cd=_mm_add_pd(cd,_mm_mul_pd(_mm_add_pd(_mm_loadu_pd(x+k+2),right1),_mm_loadu_pd(h+k+2)));
  }
  double sum=(_mm_cvtsd_f64(ab)+_mm_cvtsd_f64(_mm_unpackhi_pd(ab,ab)))+(_mm_cvtsd_f64(cd)+_mm_cvtsd_f64(_mm_unpackhi_pd(cd,cd)));
#else
  double a=0,b=0,c=0,d=0;
  for(;k+3<half;k+=4){a+=(x[k]+x[n-1-k])*h[k];b+=(x[k+1]+x[n-2-k])*h[k+1];c+=(x[k+2]+x[n-3-k])*h[k+2];d+=(x[k+3]+x[n-4-k])*h[k+3];}
  double sum=(a+b)+(c+d);
#endif
  for(;k<half;k++)sum+=(x[k]+x[n-1-k])*h[k];
  return sum+x[half]*h[half];
 }
public:
 static constexpr const char* backend() noexcept {
#if defined(__aarch64__) && defined(__ARM_NEON)
  return "NEON-f64";
#elif defined(__SSE2__) || defined(_M_X64)
  return "SSE2-f64";
#else
  return "scalar-f64";
#endif
 }
 void prepare(int f){factor=(f==2||f==4||f==8||f==16)?f:1;int length=span*factor+1;fir.assign(length,0);down.assign(2*length,0);
  const double fc=.45/factor;double sum=0;
  for(int k=0;k<length;k++){double n=k-(length-1)*.5;double h=n==0?2*fc:std::sin(2*pi*fc*n)/(pi*n);double win=.42-.5*std::cos(2*pi*k/(length-1))+.08*std::cos(4*pi*k/(length-1));fir[k]=h*win;sum+=fir[k];}
  for(auto& h:fir)h/=sum;
  for(int p=0;p<factor;p++){phase[p].fill(0);const int n=p==0?span+1:span;for(int k=0;k<n;k++)phase[p][n-1-k]=fir[p+k*factor];}
  decimation.assign(fir.rbegin(),fir.rend());
  // Guard the symmetry assumption at prepare time. Roundoff of the analytic
  // window is negligible, but asymmetric future filters retain the full dot.
  foldDecimation=factor>=4;for(std::size_t k=0;k<decimation.size()/2;k++)if(std::abs(decimation[k]-decimation[decimation.size()-1-k])>1.e-14){foldDecimation=false;break;}
  if(foldDecimation)for(std::size_t k=0;k<decimation.size()/2;k++)decimation[k]=.5*(decimation[k]+decimation[decimation.size()-1-k]);
  reset();
 }
 void reset() noexcept{up.fill(0);std::fill(down.begin(),down.end(),0);upPos=downPos=0;}
 int latency() const noexcept{return factor==1?0:span;}
 template<class Nonlinearity> float process(float x,Nonlinearity&& nonlinear) noexcept{
  if(factor==1||fir.empty())return nonlinear(x);
  constexpr std::size_t upLength=span+1;const std::size_t downLength=fir.size();
  up[upPos]=up[upPos+upLength]=x;const double* u=up.data()+upPos+upLength;double result=0;
  for(int p=0;p<factor;p++){
   const std::size_t n=p==0?span+1:span;
   const double y=dot(u-(n-1),phase[p].data(),n);
   down[downPos]=down[downPos+downLength]=nonlinear(float(y*factor));
   if(p==0){const double* d=down.data()+downPos+downLength;result=foldDecimation?symmetricDot(d-(downLength-1),decimation.data(),downLength):dot(d-(downLength-1),decimation.data(),downLength);}
   if(++downPos==downLength)downPos=0;
  }
  if(++upPos==upLength)upPos=0;return float(result);
 }
};
}
