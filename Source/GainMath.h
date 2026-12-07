#pragma once
#include <cmath>
namespace magneto {
inline float dbToLinear(float db) noexcept { return std::pow(10.0f, db / 20.0f); }
inline float mix(float dry, float wet, float proportion) noexcept {
    return dry + proportion * (wet - dry);
}
}
