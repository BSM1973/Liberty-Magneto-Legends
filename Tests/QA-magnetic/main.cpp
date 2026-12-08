#include "Magnetic/Parameters.h"
#include <cstring>
int main(){using namespace magneto::magnetic;auto c=defaults();for(unsigned i=0;i<descriptors.size();++i){auto d=descriptors[i];if(d.minimum>=d.maximum||c.values[i]<d.minimum||c.values[i]>d.maximum)return 1;for(unsigned j=0;j<i;++j)if(std::strcmp(d.id,descriptors[j].id)==0)return 2;}return 0;}