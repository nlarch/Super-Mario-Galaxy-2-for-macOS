#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using UfoPassThroughCreator=NameObj*(*)(const char*);
enum class UfoPassThroughStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct UfoPassThroughFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
UfoPassThroughStatus inspectUfoPassThrough(const StageDataHolder&,const JMapInfoIter&,UfoPassThroughFields&);
UfoPassThroughCreator sourceUfoPassThroughCreator();
const char* sourceUfoPassThroughArchive(const char* rawName,int shape);
}
