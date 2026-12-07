#pragma once
#include "Reels.h"
namespace magneto::transport {
enum class HostState { unavailable, stopped, playing, recording };
inline Mode effectiveMode(bool enabled,bool sync,HostState host,Mode freeMode) noexcept {
 if(!enabled)return Mode::stop;
 if(!sync)return freeMode;
 return host==HostState::playing||host==HostState::recording?Mode::play:Mode::stop;
}
}
