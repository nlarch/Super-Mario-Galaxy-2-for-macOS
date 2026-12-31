#pragma once
class StageDataHolder;
class JMapInfoIter;
class NameObj;
namespace NativeOriginalStageComposition {
using SpinSwitchAreaCreator = NameObj* (*)(const char*);
enum class SpinSwitchAreaStatus : unsigned {Qualified,WrongName,UnsupportedShape,UnsupportedFields,MissingRuntimeDependency};
struct SpinSwitchAreaFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,rawForm=-1,nativeForm=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 int priority=-1,follow=-1,awake=-1,appear=-1,switchA=-1,switchB=-1;
 const char* expectedMember=nullptr;
 const char* failedField=nullptr;
};
SpinSwitchAreaStatus inspectSpinSwitchArea(const StageDataHolder&,const JMapInfoIter&,SpinSwitchAreaFields&);
SpinSwitchAreaCreator sourceSpinSwitchAreaCreator();
const char* sourceSpinSwitchAreaArchive(const char* rawName,int rawForm);
}
