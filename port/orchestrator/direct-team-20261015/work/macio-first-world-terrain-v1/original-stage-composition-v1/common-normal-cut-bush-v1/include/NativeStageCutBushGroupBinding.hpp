#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using CutBushCreator=NameObj*(*)(const char*);
enum class CutBushGroupBindingStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct CutBushGroupBindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1,pathId=-1,viewGroup=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure original-row capacity inspection; no SDK singleton, actor, resource request or declaration.
CutBushGroupBindingStatus inspectCommonCutBushGroup(const StageDataHolder&,const JMapInfoIter&,CutBushGroupBindingFields&);
// Exact source-qualified creator/resource for this raw factory name; no PlantA alias.
CutBushCreator sourceCutBushGroupCreator();
const char* sourceCutBushGroupArchive(const char* rawName,int shape);
}
