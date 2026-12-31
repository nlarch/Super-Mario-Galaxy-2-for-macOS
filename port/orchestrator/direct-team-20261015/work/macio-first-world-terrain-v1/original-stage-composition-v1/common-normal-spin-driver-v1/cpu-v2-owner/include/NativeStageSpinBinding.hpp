#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class SpinBindingStatus : unsigned {Qualified, WrongName, UnsupportedFields, MissingResource, MissingRuntimeDependency};
struct SpinBindingFields {
 int placementId=-1, flightTime=-1, pathId=-1, cameraId=-1, appear=-1, messageId=-1;
 float position[3]{},rotation[3]{},scale[3]{};
 const char* failedField=nullptr;
};
SpinBindingStatus inspectCommonSpin(const JMapInfoIter&,SpinBindingFields&);
}
