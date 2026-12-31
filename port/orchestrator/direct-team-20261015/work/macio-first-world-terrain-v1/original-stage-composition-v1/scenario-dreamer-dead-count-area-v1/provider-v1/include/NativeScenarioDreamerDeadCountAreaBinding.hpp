#pragma once
class JMapInfoIter;
class NameObj;
namespace NativeOriginalStageComposition {
struct ScenarioDreamerDeadCountAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
    bool expectedOwnerLoadsCommon = false;
    int rawForm = -1;
    int nativeForm = -1;
};
// Preparatory exact data profile only: no runtime counter capability or admission.
int scenarioDreamerDeadCountAreaTupleIndex(const JMapInfoIter&, ScenarioDreamerDeadCountAreaProfile&);
NameObj* createSourceDreamerDeadCountArea(const char*);
bool dreamerDeadCountAreaManagerFresh();
}
