#pragma once

#include "ll/api/mod/NativeMod.h"

namespace skin_probe {

class SkinProbe {
public:
    static SkinProbe& getInstance();
    SkinProbe() : mSelf(*ll::mod::NativeMod::current()) {}
    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }
    bool load();
    bool enable();
    bool disable();

private:
    ll::mod::NativeMod& mSelf;
};

} // namespace skin_probe
