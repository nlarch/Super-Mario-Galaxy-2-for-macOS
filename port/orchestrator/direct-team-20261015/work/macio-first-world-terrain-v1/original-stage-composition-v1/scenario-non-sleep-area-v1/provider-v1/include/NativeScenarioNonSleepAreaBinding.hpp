#pragma once
class JMapInfoIter;
class NameObj;
namespace NativeOriginalStageComposition {
struct ScenarioNonSleepAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
    int rawForm = -1;
    int nativeForm = -1;
};
// Pure exact original32-field classification: index0 or -1/reset, no authority.
int scenarioNonSleepAreaTupleIndex(const JMapInfoIter&, ScenarioNonSleepAreaProfile&);
// Genuine plain native AreaObj(-1, actualName), shared real factory route/archiveNULL.
NameObj* createSourceNonSleepArea(const char*);
// Actual unique source-prefix manager NonSleep/config16, fresh allocated0/count0.
// Both raw NonSleepArea and existing native query NonSleepCube must select that owner.
bool nonSleepAreaManagerFresh();
}
