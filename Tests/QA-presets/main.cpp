#include "Presets/FactoryBank.h"
#include <set>
#include <tuple>
int main(){using namespace magneto::presets;std::set<std::tuple<int,int,float,float,float,float>> seen;for(int i=0;i<count;i++){auto e=entry(i);if(e.model<0||e.model>=80||e.style<0||e.style>=5||e.input<-24||e.input>24||e.drive<0||e.drive>24||e.output<-24||e.output>24||e.mix<0||e.mix>100)return 1;seen.emplace(e.model,e.style,e.input,e.drive,e.output,e.mix);}return seen.size()==count?0:2;}
