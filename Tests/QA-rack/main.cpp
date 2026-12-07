#include "Rack/Rack.h"
#include <set>
int main(){using namespace magneto::rack;std::set<std::string_view> unique(names.begin(),names.end());if(unique.size()!=80)return 1;Rack r;for(auto s:r.all())if(s.id!=-1||s.active)return 2;for(int i=0;i<8;i++)if(!r.load(i,i))return 3;if(r.load(8,0)||r.load(0,80)||!r.duplicate(0,7)||!r.swap(0,1)||r.all()[0].id!=1||r.all()[7].id!=0||!r.clear(7)||r.activate(7,true))return 4;return 0;}
