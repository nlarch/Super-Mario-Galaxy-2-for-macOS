#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class SkyBindingStatus : unsigned { Qualified, WrongName, UnsupportedFields, MissingResource };
struct SkyBindingFields {
    int placementId = -1;
    int arg0 = -1;
    float position[3] = {};
    float rotation[3] = {};
    float scale[3] = {};
    const char* failedField = nullptr;
};
SkyBindingStatus inspectCommonSky(const JMapInfoIter&, SkyBindingFields&);
}
