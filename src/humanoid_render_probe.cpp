#include "ll/api/memory/Hook.h"
#include "mod/SkinProbe.h"
#include "mc/client/renderer/actor/DataDrivenRenderer_tempComponent_HumanoidAdditionalRendering.h"

#include <atomic>
#include <cstdint>

// Read-only diagnostic: call the original player-model rendering path unchanged,
// then record only the first few calls so the log stays small.
LL_AUTO_TYPE_INSTANCE_HOOK(
    HumanoidRenderObserver,
    ll::memory::HookPriority::Normal,
    DataDrivenRenderer_tempComponent_HumanoidAdditionalRendering,
    &DataDrivenRenderer_tempComponent_HumanoidAdditionalRendering::$render,
    void,
    BaseActorRenderContext& renderContext,
    ActorRenderData& actorRenderData,
    RenderParams& renderParams
) {
    origin(renderContext, actorRenderData, renderParams);

    static std::atomic<std::uint32_t> observedCalls{0};
    auto const callIndex = observedCalls.fetch_add(1, std::memory_order_relaxed);
    if (callIndex < 16) {
        skin_probe::SkinProbe::getInstance().getSelf().getLogger().info(
            "Humanoid render observed: call={}", callIndex + 1
        );
    }
}
