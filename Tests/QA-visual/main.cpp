#include "Rack/VisualProfile.h"
#include <set>
#include <tuple>
#include <iostream>
int main(){using namespace magneto::rack;int counts[7]{};for(int i=0;i<80;i++){auto p=profile(i);if(p.category!=i/8||p.spokes<3||p.spokes>5||p.speed<=0)return 1;++counts[int(p.kind)];}for(int n:counts)if(n==0)return 2;if(profile(48).kind!=Kind::cassette||profile(56).kind!=Kind::loop||profile(67).kind!=Kind::drum||profile(68).kind!=Kind::disc||profile(66).kind!=Kind::wire)return 3;std::cout<<"80 visual profile entries; seven transport types\n";}
