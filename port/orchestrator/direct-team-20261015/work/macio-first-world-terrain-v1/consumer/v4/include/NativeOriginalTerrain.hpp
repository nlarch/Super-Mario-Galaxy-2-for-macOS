#pragma once
#include "OriginalTerrainSelection.hpp"
#include "NativeOriginalTerrainObservation.hpp"
#include <JSystem/JGeometry/TVec.hpp>
class LiveActor;
namespace NativeFirstWorld {
// Private, opt-in scene assembly. Borrowed tables remain owned by StageDataHolder.
bool enabled();
// Game-thread writers only; app sees the SDK-free reader above.
void publishOriginalTerrainObservation(const Observation& value);
void invalidateOriginalTerrainObservation(std::uint64_t generation);
LiveActor* initialize(StageDataHolder& root, TVec3f& startPosition, TVec3f& startRotation);
}
