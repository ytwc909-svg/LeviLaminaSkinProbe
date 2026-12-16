#include "mod/SkinProbe.h"

#include "ll/api/mod/RegisterHelper.h"

namespace skin_probe {

SkinProbe& SkinProbe::getInstance() {
    static SkinProbe instance;
    return instance;
}

bool SkinProbe::load() {
    getSelf().getLogger().info("Skin update probe loaded. No skin or renderer changes are made.");
    return true;
}

bool SkinProbe::enable() {
    getSelf().getLogger().info("Skin update probe enabled.");
    return true;
}

bool SkinProbe::disable() {
    getSelf().getLogger().info("Skin update probe disabled.");
    return true;
}

} // namespace skin_probe

LL_REGISTER_MOD(skin_probe::SkinProbe, skin_probe::SkinProbe::getInstance());
