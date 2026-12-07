#pragma once
#include "Rack.h"
#include <cstdint>
namespace magneto::rack {
enum class Kind { reel, cassette, loop, drum, disc, wire, film };
struct Artwork {float reelScale,spacing,headWidth;int guides;};
// Original Liberty artwork variants; not measured hardware dimensions.
inline constexpr Artwork artwork(int id){
 constexpr Artwork a[10][8]={
  {{0.940f,0.225f,0.200f,2},{0.994f,0.234f,0.224f,3},{1.048f,0.243f,0.248f,4},{0.976f,0.252f,0.272f,2},{1.030f,0.261f,0.212f,3},{0.958f,0.270f,0.236f,4},{1.012f,0.225f,0.260f,2},{0.940f,0.234f,0.200f,3}},
  {{0.958f,0.243f,0.212f,3},{1.012f,0.252f,0.236f,4},{0.940f,0.261f,0.260f,2},{0.994f,0.270f,0.200f,3},{1.048f,0.225f,0.224f,4},{0.976f,0.234f,0.248f,2},{1.030f,0.243f,0.272f,3},{0.958f,0.252f,0.212f,4}},
  {{0.976f,0.261f,0.224f,4},{1.030f,0.270f,0.248f,2},{0.958f,0.225f,0.272f,3},{1.012f,0.234f,0.212f,4},{0.940f,0.243f,0.236f,2},{0.994f,0.252f,0.260f,3},{1.048f,0.261f,0.200f,4},{0.976f,0.270f,0.224f,2}},
  {{0.994f,0.225f,0.236f,2},{1.048f,0.234f,0.260f,3},{0.976f,0.243f,0.200f,4},{1.030f,0.252f,0.224f,2},{0.958f,0.261f,0.248f,3},{1.012f,0.270f,0.272f,4},{0.940f,0.225f,0.212f,2},{0.994f,0.234f,0.236f,3}},
  {{1.012f,0.243f,0.248f,3},{0.940f,0.252f,0.272f,4},{0.994f,0.261f,0.212f,2},{1.048f,0.270f,0.236f,3},{0.976f,0.225f,0.260f,4},{1.030f,0.234f,0.200f,2},{0.958f,0.243f,0.224f,3},{1.012f,0.252f,0.248f,4}},
  {{1.030f,0.261f,0.260f,4},{0.958f,0.270f,0.200f,2},{1.012f,0.225f,0.224f,3},{0.940f,0.234f,0.248f,4},{0.994f,0.243f,0.272f,2},{1.048f,0.252f,0.212f,3},{0.976f,0.261f,0.236f,4},{1.030f,0.270f,0.260f,2}},
  {{1.048f,0.225f,0.272f,2},{0.976f,0.234f,0.212f,3},{1.030f,0.243f,0.236f,4},{0.958f,0.252f,0.260f,2},{1.012f,0.261f,0.200f,3},{0.940f,0.270f,0.224f,4},{0.994f,0.225f,0.248f,2},{1.048f,0.234f,0.272f,3}},
  {{0.940f,0.243f,0.200f,3},{0.994f,0.252f,0.224f,4},{1.048f,0.261f,0.248f,2},{0.976f,0.270f,0.272f,3},{1.030f,0.225f,0.212f,4},{0.958f,0.234f,0.236f,2},{1.012f,0.243f,0.260f,3},{0.940f,0.252f,0.200f,4}},
  {{0.958f,0.261f,0.212f,4},{1.012f,0.270f,0.236f,2},{0.940f,0.225f,0.260f,3},{0.994f,0.234f,0.200f,4},{1.048f,0.243f,0.224f,2},{0.976f,0.252f,0.248f,3},{1.030f,0.261f,0.272f,4},{0.958f,0.270f,0.212f,2}},
  {{0.976f,0.225f,0.224f,2},{1.030f,0.234f,0.248f,3},{0.958f,0.243f,0.272f,4},{1.012f,0.252f,0.212f,2},{0.940f,0.261f,0.236f,3},{0.994f,0.270f,0.260f,4},{1.048f,0.225f,0.200f,2},{0.976f,0.234f,0.224f,3}}
 };return id>=0&&id<80?a[id/8][id%8]:a[0][0];
}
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
 // Reference rack overrides: original Liberty artwork, not historical measurements.
 if(i==0)return {kind,0xff858b90,3,false,category,30};
 if(i==9)return {kind,0xffa5adb3,5,true,category,30};
 if(i==21)return {kind,0xff7c6250,3,false,category,15};
 if(i==28)return {kind,0xff9a8057,3,false,category,7.5};
 if(i==36)return {kind,0xff89949b,3,false,category,7.5};
 return {kind,metals[(i+category)%10],i%4==1?5:i%4==2?4:3,i%4==1,category,speed};
}
}
