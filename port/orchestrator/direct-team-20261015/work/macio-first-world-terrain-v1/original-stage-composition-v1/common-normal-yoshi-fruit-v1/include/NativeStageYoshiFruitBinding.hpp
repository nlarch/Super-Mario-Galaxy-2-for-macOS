#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using YoshiFruitCreator=NameObj*(*)(const char*);
enum class YoshiFruitStatus {
 Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency
};
struct YoshiFruitFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
YoshiFruitStatus inspectYoshiFruit(const StageDataHolder&,const JMapInfoIter&,YoshiFruitFields&);
YoshiFruitCreator sourceYoshiFruitCreator();
const char* sourceYoshiFruitArchive(const char* rawName,int shape);
}
