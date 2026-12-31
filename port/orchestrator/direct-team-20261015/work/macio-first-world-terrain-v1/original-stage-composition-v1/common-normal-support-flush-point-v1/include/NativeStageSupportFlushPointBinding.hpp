#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using SupportFlushPointCreator=NameObj*(*)(const char*);
enum class SupportFlushPointBindingStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct SupportFlushPointBindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1,pathId=-1,viewGroup=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure original-row capacity inspection; no SDK singleton, actor, resource request or declaration.
SupportFlushPointBindingStatus inspectCommonSupportFlushPoint(const StageDataHolder&,const JMapInfoIter&,SupportFlushPointBindingFields&);
// Exact source-qualified creator/resource for this raw factory name; no alias or absent-owner substitution.
SupportFlushPointCreator sourceSupportFlushPointCreator();
const char* sourceSupportFlushPointArchive(const char* rawName,int shape);
}
