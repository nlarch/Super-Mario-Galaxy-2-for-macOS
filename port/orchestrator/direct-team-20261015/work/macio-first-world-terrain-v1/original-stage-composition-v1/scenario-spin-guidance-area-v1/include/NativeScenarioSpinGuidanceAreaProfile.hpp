#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
struct ScenarioSpinGuidanceAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
};
// Pure exact original 32-field tuple classification. No owner, player, switch or manager access.
// Caller proves ScenarioHigh, actual owner/_F4/resident buffer and one unique tuple credit.
// Returns 0 for the one original Scenario tuple or -1/reset. Old Common is separate.
int scenarioSpinGuidanceAreaTupleIndex(const JMapInfoIter&, ScenarioSpinGuidanceAreaProfile&);
}
