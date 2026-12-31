#pragma once
class StageDataHolder;
class JMapInfoIter;
class NameObj;
class StarPieceFollowGroup;
namespace NativeOriginalStageComposition {
using StarPieceFollowGroupCreator=NameObj*(*)(const char*);
enum class StarPieceFollowGroupStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct StarPieceFollowGroupFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,row=-1,placementId=-1,rawShape=-1;
 int rawArgs[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 int expectedSwitchA=-1,expectedSwitchB=-1,generatorId=-1;
 int expectedChildren=-1,timeLimit=-1;
 float radius=0.0f,velocityLead=0.0f;
 const char* expectedZoneName=nullptr;
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure row matching grants no phase, owner, runtime or child authority.
int scenarioStarPieceFollowGroupTupleIndex(const JMapInfoIter&,StarPieceFollowGroupFields&);
StarPieceFollowGroupStatus inspectSourceStarPieceFollowGroup(const StageDataHolder&,const JMapInfoIter&,StarPieceFollowGroupFields&);
StarPieceFollowGroupCreator sourceStarPieceFollowGroupCreator();
const char* sourceStarPieceFollowGroupArchive(const char* rawName,int rawShape);
// The existing scene Context owns the exact two parent records. Initializing
// permits source initialization without early Avatar publication.
void beginSourceStarPieceFollowGroup(StarPieceFollowGroup&,const JMapInfoIter&);
void finishSourceStarPieceFollowGroup(const StarPieceFollowGroup&);
void requireSourceStarPieceFollowGroupCurrent(const StarPieceFollowGroup*);
// Only at actual axes/position/velocity reads; real player/publication/rush
// eligibility, never a substitute vector, fake phase or ignored callback.
void requireSourceStarPieceFollowGroupPlayerFrame(const StarPieceFollowGroup*);
// Identity-only retirement must also work after scene/lease revocation.
void retireSourceStarPieceFollowGroup(const StarPieceFollowGroup*);
}
