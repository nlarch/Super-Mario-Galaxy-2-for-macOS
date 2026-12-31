#pragma once
#include <cstdint>
class MapObjActor;
namespace NativeOriginalStageComposition {
// Source constructor scalar order only; portable private values, never an SDK overlay.
struct SourceAsteroidBCameraParameters { std::int32_t i0=0;float f1=0.0f,f2=0.0f;std::int32_t i3=0;float f4=0.0f; };
struct SourceAsteroidBPadParameters { std::int32_t i0=0,i1=0,i2=0;float f3=0.0f; };
static_assert(sizeof(SourceAsteroidBCameraParameters)==20&&sizeof(SourceAsteroidBPadParameters)==16,"source scalar record widths");
// Match source actor identity before SDK. Foreign pointers return without borrowing.
void requireSourceAsteroidBResourcesBeforeModel(MapObjActor&);
void initializeSourceAsteroidBParametersAfterModel(MapObjActor&);
// At the genuine appearance branch: actual current Sound4 and live empty group.
void triggerSourceAsteroidBAppear(MapObjActor&);
}
