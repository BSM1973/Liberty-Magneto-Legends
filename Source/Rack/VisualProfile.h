#pragma once
#include "Rack.h"
#include <cstdint>
namespace magneto::rack {
enum class Kind { reel, cassette, loop, drum, disc, wire, film };
struct VisualProfile { Kind kind; uint32_t metal; int spokes; bool perforated; int category; double speed; };
inline constexpr uint32_t metals[]={0xff8a9197,0xffa38c64,0xff4a535b,0xffb1b8bb,0xff92725a,0xff718482,0xff626d83,0xffc4ac80,0xff6d665c,0xff848893};
inline constexpr VisualProfile profile(int i) {
 if(i<0||i>=80)return {Kind::reel,metals[0],3,false,0,15};
 int category=i/8;
 Kind kind=Kind::reel;
 if(category==6||i==75)kind=Kind::cassette;
 if(category==7||i==70||i==71||i==77)kind=Kind::loop;
 if(i==66)kind=Kind::wire;
 if(i==67)kind=Kind::drum;
 if(i==68)kind=Kind::disc;
 if(i==69)kind=Kind::film;
 double speed=kind==Kind::cassette?1.875:category<2?30:category==2?15:7.5;
 if(i>=52&&i<=55)speed=3.75;
 return {kind,metals[(i+category)%10],i%4==1?5:i%4==2?4:3,i%4==1,category,speed};
}
}
