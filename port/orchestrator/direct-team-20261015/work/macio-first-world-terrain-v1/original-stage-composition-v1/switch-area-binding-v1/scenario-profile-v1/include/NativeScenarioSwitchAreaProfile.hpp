#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
struct ScenarioSwitchAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
};
// Pure exact original tuple classification, no scene/player/switch/manager access or authority.
// Caller proves ScenarioHigh/actual owner/_F4/resident buffer and unique tuple credit.
// Returns exact source index0..5, or -1/reset. Common44 remain a separate accepted profile.
int scenarioSwitchAreaTupleIndex(const JMapInfoIter&, ScenarioSwitchAreaProfile&);
}
