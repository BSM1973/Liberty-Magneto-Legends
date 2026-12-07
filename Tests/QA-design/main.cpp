#include "UI/Geometry.h"
#include <utility>
int main(){using namespace magneto::ui;for(auto sz:{std::pair<int,int>{1568,986},{1280,800},{960,600},{1920,1200}}){auto l=layout(sz.first,sz.second);for(int i=1;i<6;i++)if(l[i-1].bottom()>l[i].y)return 1;for(int i=0;i<8;i++){auto a=slot(l[3],i);if(a.w<=0||a.h<=0||a.right()>l[3].right()||a.bottom()>l[3].bottom())return 2;for(int j=0;j<i;j++){auto b=slot(l[3],j);if(a.x<b.right()&&a.right()>b.x&&a.y<b.bottom()&&a.bottom()>b.y)return 3;}}}return 0;}
