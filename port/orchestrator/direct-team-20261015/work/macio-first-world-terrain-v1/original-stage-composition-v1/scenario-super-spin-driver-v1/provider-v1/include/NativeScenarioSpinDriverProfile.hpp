#pragma once
#include "NativeStageSpinBinding.hpp"
namespace NativeOriginalStageComposition {
struct ScenarioSpinDriverProfile {
 int tupleIndex=-1,row=-1,placementId=-1;
 const char* zoneName=nullptr;
 const char* member=nullptr;
};
// Pure row/profile match; supplies no phase, owner or lifetime authority.
int scenarioSpinDriverTupleIndex(const JMapInfoIter&,ScenarioSpinDriverProfile&);
SpinBindingStatus inspectScenarioSpin(const JMapInfoIter&,SpinBindingFields&);
// Implemented by the actual SDI Context; placement only, no early Avatar read.
void requireScenarioSpinDriverPlacement(const JMapInfoIter&);
}
