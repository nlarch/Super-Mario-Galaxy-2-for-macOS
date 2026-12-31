#pragma once
class StageDataHolder; class JMapInfoIter; class NameObj;
namespace NativeOriginalStageComposition {
using AsteroidBCreator = NameObj*(*)(const char*);
enum class AsteroidBStatus { Qualified, WrongName, UnsupportedFields, MissingResource, MissingRuntimeDependency };
struct AsteroidBFields {
 int tupleIndex=-1, expectedZone=-1, row=-1, placementId=-1, rawShape=-1;
 int rawArgs[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 const char* expectedZoneName=nullptr;
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure tuple/data inspection; current SDI phase/owner/member-buffer/credits are separate.
int scenarioAsteroidBTupleIndex(const JMapInfoIter&,AsteroidBFields&);
AsteroidBStatus inspectAsteroidB(const StageDataHolder&,const JMapInfoIter&,AsteroidBFields&);
AsteroidBCreator sourceAsteroidBCreator();
const char* sourceAsteroidBArchive(const char* rawName,int rawShape);
}
