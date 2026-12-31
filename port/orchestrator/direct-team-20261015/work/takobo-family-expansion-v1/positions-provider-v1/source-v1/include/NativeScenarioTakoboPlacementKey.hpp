#pragma once
class SceneDataInitializer;
class StageDataHolder;
class JMapInfo;
namespace NativeOriginalTakobo { class Profile; }
namespace NativeOriginalStageComposition {
// A copied identity, never a caller-supplied capability. Defined only by LMS SDI.
struct ScenarioTakoboPlacementKey {
 const SceneDataInitializer* initializer=nullptr;
 unsigned long long generation=0;
 const StageDataHolder* owner=nullptr;
 const JMapInfo* table=nullptr;
 int row=-1;
 int placementId=-1;
};
// Unique ProfileBound POD match before Profile/actor/SDK borrow. Real Bound lease,
// owner/table/row/id/generation validated. No Producer/Ready requirement or recursion.
ScenarioTakoboPlacementKey requireSourceScenarioTakoboProfilePlacement(const NativeOriginalTakobo::Profile*);
}
