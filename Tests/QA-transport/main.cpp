#include "Transport/Reels.h"
#include <limits>
#include <iostream>
using namespace magneto::transport;
int fail(int n,const char* why){std::cerr<<why<<"\n";return n;}
int main(){Reels r;auto initial=r.frame();r.mode(Mode::play);for(int i=0;i<600;i++)r.advance(1./60);auto p=r.frame();
if(!(p.position>initial.position&&p.supply<initial.supply&&p.takeup>initial.takeup&&p.a!=p.b))return fail(1,"play movement");
if(std::abs(p.supply*p.supply+p.takeup*p.takeup-initial.supply*initial.supply-initial.takeup*initial.takeup)>1e-10)return fail(2,"tape conservation");
r.mode(Mode::rewind);for(int i=0;i<600;i++)r.advance(1./60);if(r.frame().position>=p.position)return fail(3,"rewind");
r.mode(Mode::stop);for(int i=0;i<600;i++)r.advance(1./60);if(r.frame().velocity!=0)return fail(4,"stop settling");
r.seek(1);r.mode(Mode::play);r.advance(.1);if(r.frame().position!=1||r.frame().velocity!=0)return fail(5,"end stop");
r.seek(0);r.mode(Mode::rewind);r.advance(.1);if(r.frame().position!=0||r.frame().velocity!=0)return fail(6,"start stop");
r.seek(.5);r.mode(Mode::play);r.advance(.1);r.seek(1);if(r.frame().velocity!=0)return fail(7,"seek resets velocity");
r.advance(std::numeric_limits<double>::quiet_NaN());if(!std::isfinite(r.frame().position))return fail(8,"nonfinite dt");std::cout<<"8 transport checks passed\n";return 0;}
