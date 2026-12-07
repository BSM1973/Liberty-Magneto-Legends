#include "GainMath.h"
#include <iostream>
#include <cmath>
int main() {
    const auto close=[](float a,float b){return std::isfinite(a)&&std::abs(a-b)<0.0001f;};
    if (!close(magneto::dbToLinear(0.f),1.f) ||
        !close(magneto::dbToLinear(20.f),10.f) ||
        !close(magneto::dbToLinear(-20.f),0.1f) ||
        !close(magneto::mix(0.25f,0.75f,0.f),0.25f) ||
        !close(magneto::mix(0.25f,0.75f,1.f),0.75f) ||
        !close(magneto::mix(0.25f,0.75f,0.5f),0.5f)) {
        std::cerr << "Gain or blend regression\n"; return 1;
    }
    std::cout << "Gain and blend checks passed\n"; return 0;
}
