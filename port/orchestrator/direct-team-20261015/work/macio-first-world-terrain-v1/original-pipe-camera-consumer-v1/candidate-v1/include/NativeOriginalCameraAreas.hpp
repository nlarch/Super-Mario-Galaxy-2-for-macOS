#pragma once
#include <cstdint>
class StageDataHolder;
class MarioActor;
namespace NativeOriginalCameraAreas {
struct Selection;
Selection* initialize(StageDataHolder&, std::uint64_t generation);
void validateLoaded(Selection&, std::uint64_t generation);
void reportAfterCalc(Selection&, const MarioActor&, std::uint64_t generation, std::uint64_t controlCalls);
void invalidate(Selection&);
}
