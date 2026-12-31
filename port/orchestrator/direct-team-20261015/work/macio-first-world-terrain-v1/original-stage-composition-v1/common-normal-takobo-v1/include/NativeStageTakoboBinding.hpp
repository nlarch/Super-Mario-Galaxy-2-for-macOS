#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Pure preflight only. Qualified does not construct an actor, mount resources, read/write switches or admit all Takobo profiles.
enum class TakoboBindingStatus : unsigned { Qualified, WrongName, UnsupportedFields, MissingResource, MissingRuntimeDependency };
struct TakoboBindingFields {
 int placementId=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 int switchDead=-1;
 const char* failedField=nullptr;
};
TakoboBindingStatus inspectCommonTakobo(const JMapInfoIter&,TakoboBindingFields&);
}
