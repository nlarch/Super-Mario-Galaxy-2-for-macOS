#pragma once
#include <cstdint>
class SceneDataInitializer;
namespace NativeSceneMessages { struct SceneToken; }
namespace NativeCompositionStarPool {
enum class Status : std::uint8_t {
    Prepared, PoolReady, Invalidated, UnsupportedProfile, WrongOwner,
    WrongPhase, StaleGeneration, MissingRuntimeDependency, UnexpectedPoolState
};
// Owner-thread only, before the sole native MR::createStarPiece call.
Status begin(SceneDataInitializer&, std::uint64_t generation,
             const NativeSceneMessages::SceneToken&);
// Verifies the real pool after that native call; no emission authority.
Status finish(SceneDataInitializer&, std::uint64_t generation,
              const NativeSceneMessages::SceneToken&);
// Before restart/heap teardown. Matching repeated invalidation is idempotent.
Status invalidate(const SceneDataInitializer&, std::uint64_t generation);
const char* statusName(Status);
}
