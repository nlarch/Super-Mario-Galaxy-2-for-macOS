#pragma once
class AreaObj;
class JMapInfoIter;
class NameObj;
namespace NativeOriginalStageComposition {
struct ScenarioDepthOfFieldAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
};
// Pure exact original32-field classification: index0 or -1/reset. No authority granted.
int scenarioDepthOfFieldAreaTupleIndex(const JMapInfoIter&, ScenarioDepthOfFieldAreaProfile&);
// Actual native class factory shared across all resolution phases; actual archiveNULL.
NameObj* createSourceDepthOfFieldArea(const char*);
void beginSourceDepthOfFieldArea(AreaObj&, const JMapInfoIter&);
void finishSourceDepthOfFieldArea(const AreaObj&);
void requireSourceDepthOfFieldAreaCurrent(const AreaObj*);
}
