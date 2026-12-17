#include "ll/api/memory/Hook.h"
#include "mod/SkinProbe.h"
#include "mc/client/model/models/Model.h"

#include <atomic>
#include <cstdint>

// Read-only diagnostic: observe the actor-aware model render call, then forward
// unchanged to the original implementation.
using ActorModelRender = void (Model::*)(
    BaseActorRenderContext&, Actor&, float, float, float, float, float, float
);

LL_AUTO_TYPE_INSTANCE_HOOK(
    PlayerModelRenderObserver,
    ll::memory::HookPriority::Normal,
    Model,
    static_cast<ActorModelRender>(&Model::$render),
    void,
    BaseActorRenderContext& renderContext,
    Actor& actor,
    float time,
    float r,
    float bob,
    float yRot,
    float xRot,
    float scale
) {
    origin(renderContext, actor, time, r, bob, yRot, xRot, scale);

    static std::atomic<std::uint32_t> observedCalls{0};
    auto const callIndex = observedCalls.fetch_add(1, std::memory_order_relaxed);
    if (callIndex < 16) {
        skin_probe::SkinProbe::getInstance().getSelf().getLogger().info(
            "Actor model render observed: call={}", callIndex + 1
        );
    }
}
