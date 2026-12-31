#pragma once
#include <cstdint>
namespace NativeMarioFixture {
enum class LifecyclePhase : std::uint8_t {
    Dormant, Constructing, Constructed, Init2Returned, Started, Controlled,
    RestartRequested, Destroying, Destroyed
};
struct LifecycleSnapshot {
    std::uint64_t generation;
    std::uint64_t controlCalls;
    LifecyclePhase phase;
    bool actorPresent;
    bool init2Returned;
    bool startReturned;
    bool stable;
};
// Read-only publication of real scene callbacks; stable=false means a concurrent transition.
LifecycleSnapshot observeLifecycle();
// Only the actual completed miss/wipe caller may request the same authored scene again.
void requestRestartAfterMiss();
}
