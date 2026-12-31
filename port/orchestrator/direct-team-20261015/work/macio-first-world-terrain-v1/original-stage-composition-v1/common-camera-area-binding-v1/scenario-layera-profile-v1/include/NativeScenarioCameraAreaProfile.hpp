#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
struct ScenarioCameraAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
};
// Pure original tuple/data classification only. Caller proves actual queue and owner/table buffer.
// Returns the exact admitted index, or -1 with output reset. No SceneObj or current-placement query.
int scenarioCameraAreaTupleIndex(const JMapInfoIter&, ScenarioCameraAreaProfile&);
// Exact eight-argument combinations only, for actual CameraArea entry already qualified at init.
bool scenarioCameraArgumentsSupported(const int*);
}
