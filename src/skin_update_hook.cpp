#include "ll/api/memory/Hook.h"
#include "mod/SkinProbe.h"
#include "mc/client/components/ClientSkinSystem.h"

#include <functional>

// This observer leaves the original game function and its inputs untouched.
// Signature is copied from LeviLamina's generated ClientSkinSystem client header.
LL_AUTO_TYPE_STATIC_HOOK(
    SkinUpdateObserver,
    ll::memory::HookPriority::Normal,
    ClientSkinSystem,
    &ClientSkinSystem::_updateClientSkin,
    void,
    IClientInstance& client,
    Bedrock::NotNullNonOwnerPtr<ResourceLoadManager> resourceLoadManager,
    ClientSkin& clientSkin,
    SerializedSkinRef const& skin,
    mce::Image const* image,
    mce::Image const* capeImage,
    bool isAsync,
    std::function<void()> geoFinishedCallback
) {
    origin(client, resourceLoadManager, clientSkin, skin, image, capeImage, isAsync, geoFinishedCallback);

    skin_probe::SkinProbe::getInstance().getSelf().getLogger().info(
        "Skin update observed: skin image {}, cape image {}, async {}",
        image != nullptr,
        capeImage != nullptr,
        isAsync
    );
}
