#pragma once
#include "NativeOriginalStageComposition.hpp"
class StageDataHolder;
class PlacementInfoOrdered;
namespace NativeOriginalStageComposition {
bool qualifyCommon(StageDataHolder&,PlacementInfoOrdered&,PlacementInfoOrdered&);
bool qualifyScenario(StageDataHolder&,PlacementInfoOrdered&,PlacementInfoOrdered&,PlacementInfoOrdered&);
void requireFileLoad(bool scenario);
void requirePlacement();
void requireQueueEffect(const PlacementInfoOrdered&,bool placement);
}
