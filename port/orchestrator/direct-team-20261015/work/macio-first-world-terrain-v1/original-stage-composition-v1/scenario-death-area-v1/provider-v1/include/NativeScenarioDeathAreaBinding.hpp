#pragma once
class AreaObj;
class JMapInfoIter;
class NameObj;
namespace NativeOriginalStageComposition {
struct ScenarioDeathAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
};
// Pure exact original 32-field tuple, index0 or -1/reset; grants no runtime authority.
int scenarioDeathAreaTupleIndex(const JMapInfoIter&, ScenarioDeathAreaProfile&);
// The actual typed native factory used by the shared Name2CreateFunc route; archive is genuinely NULL.
NameObj* createSourceDeathArea(const char*);
// Unique record owned by existing scene Context; init does not borrow Avatar/Mario.
void beginSourceDeathArea(AreaObj&, const JMapInfoIter&);
void finishSourceDeathArea(const AreaObj&);
// Fences POD identity/stage, owner/thread/generation/epoch before any AreaObj/form/player borrow.
void requireSourceDeathAreaCurrent(const AreaObj*);
}
