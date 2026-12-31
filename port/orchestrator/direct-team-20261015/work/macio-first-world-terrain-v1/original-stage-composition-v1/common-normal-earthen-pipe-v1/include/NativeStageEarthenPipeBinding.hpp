#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using EarthenPipeCreator=NameObj*(*)(const char*);
enum class EarthenPipeBindingStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct EarthenPipeBindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1,pairKey=-1,cameraSetId=-1,brkFrame=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 bool scenarioLayer=false;
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Actual ownerFor/row only: no SDK singleton, actor/resource request, mediator entry or binding effects.
EarthenPipeBindingStatus inspectEarthenPipe(const StageDataHolder&,const JMapInfoIter&,EarthenPipeBindingFields&);
EarthenPipeCreator sourceEarthenPipeCreator();
const char* sourceEarthenPipeArchive(const char* rawName,int shape);
}
