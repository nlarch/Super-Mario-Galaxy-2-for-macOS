#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using KickStoneCreator=NameObj*(*)(const char*);
enum class KickStoneStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct KickStoneFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
KickStoneStatus inspectKickStone(const StageDataHolder&,const JMapInfoIter&,KickStoneFields&);
KickStoneCreator sourceKickStoneCreator();
const char* sourceKickStoneArchive(const char* rawName,int shape);
}
