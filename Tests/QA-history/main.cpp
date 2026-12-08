#include "Rack/History.h"
#include <string_view>
#include <set>
int main(){std::set<std::string_view> names,notes;for(auto& e:magneto::history::entries){if(!*e.inspiration||!*e.study)return 1;names.insert(e.inspiration);notes.insert(e.study);}return names.size()==80&&notes.size()==80?0:2;}