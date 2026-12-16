#include "ll/api/memory/Hook.h"
#include "mod/SkinProbe.h"
#include "mc/client/components/ClientSkinSystem.h"
#include "mc/deps/core/image/Image.h"

#include <cstddef>
#include <cstdint>
#include <functional>

namespace {
struct ImageSummary {
    bool present = false;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::size_t byteCount = 0;
    std::uint64_t fnv64 = 0;
};

ImageSummary summarize(mce::Image const* image) {
    ImageSummary result{};
    if (image == nullptr) {
        return result;
    }

    result.present = true;
    result.width = image->mWidth;
    result.height = image->mHeight;
    result.byteCount = image->mImageBytes.size();

    constexpr std::uint64_t offsetBasis = 14695981039346656037ull;
    constexpr std::uint64_t prime = 1099511628211ull;
    std::uint64_t hash = offsetBasis;
    auto const* bytes = reinterpret_cast<std::uint8_t const*>(image->mImageBytes.data());
    if (bytes != nullptr) {
        for (std::size_t i = 0; i < result.byteCount; ++i) {
            hash ^= bytes[i];
            hash *= prime;
        }
        result.fnv64 = hash;
    }
    return result;
}
} // namespace

// This observer leaves the original game function and its inputs untouched.
// It logs image metadata and a fingerprint only; it never writes or logs pixel data.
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

    auto const skinInfo = summarize(image);
    auto const capeInfo = summarize(capeImage);
    skin_probe::SkinProbe::getInstance().getSelf().getLogger().info(
        "Skin update: skin present={} size={}x{} bytes={} fnv64={}; cape present={} size={}x{} bytes={} fnv64={}; async={}",
        skinInfo.present,
        skinInfo.width,
        skinInfo.height,
        skinInfo.byteCount,
        skinInfo.fnv64,
        capeInfo.present,
        capeInfo.width,
        capeInfo.height,
        capeInfo.byteCount,
        capeInfo.fnv64,
        isAsync
    );
}
