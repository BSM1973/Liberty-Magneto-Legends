#pragma once
#include <array>
#include <algorithm>
namespace magneto::magnetic {
template<unsigned Capacity> class FixedDelay {
 std::array<float,Capacity> data{};unsigned pos=0,length=0;
public:
 void prepare(unsigned n) noexcept{length=std::min(n,Capacity);reset();}
 void reset() noexcept{data.fill(0.f);pos=0;}
 float process(float x) noexcept{if(!length)return x;float y=data[pos];data[pos]=x;if(++pos==length)pos=0;return y;}
};
}
