#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;
namespace NativeOriginalStageComposition {
using PlantCreator=NameObj*(*)(const char*);
enum class PlantGroupBindingStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct PlantGroupBindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,shape=-1,pathId=-1,viewGroup=-1;
 int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure actual-owner preflight; no actor, switch, declaration, mount/request, premature global SDH access.
PlantGroupBindingStatus inspectCommonPlantGroup(const StageDataHolder&,const JMapInfoIter&,PlantGroupBindingFields&);
// The actual native PlantGroup creator shared by the source shape route and its capacity gate.
PlantCreator sourcePlantGroupCreator();
// Exact admitted model resource names from raw PlantA and shapes0/7/8; nullptr for foreign.
const char* sourcePlantGroupArchive(const char* rawName,int shape);
}
