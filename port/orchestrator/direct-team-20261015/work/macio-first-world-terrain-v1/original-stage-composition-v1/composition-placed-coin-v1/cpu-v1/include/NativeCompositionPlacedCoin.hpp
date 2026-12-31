#pragma once
class JMapInfoIter; class StageDataHolder; class PlacementInfoOrdered;
class NameObj; class Coin; class HitSensor; class Nerve;
namespace NativeCompositionPlacedCoin {
enum class BindingStatus { Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency };
struct BindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,poseArgument=-1;
 const char* expectedMember=nullptr;
 bool commonInitialization=false;
 const char* failedField=nullptr;
};
// Pure queue preflight; actual ownerFor/provenance and exact member buffer remain caller obligations.
BindingStatus inspect(const StageDataHolder& owner,const JMapInfoIter&,BindingFields&);
// Existing native PlacementInfoOrdered caller brackets its unchanged creator/init.
void beginPlacement(const PlacementInfoOrdered&,const JMapInfoIter&,const char* japaneseName);
void finishPlacement(const NameObj&);
// Actual native createDirectSetCoin: before new, before selfdeclare, after selfdeclare.
void requireCreator(const char* japaneseName);
void beforeSelfDeclaration(Coin&);
void afterSelfDeclaration(Coin&);
// Fenced pointer identity lookup, false only for a non-placed candidate in the real scene.
bool isPlaced(const Coin&);
// Native fallback init core, followed by the unchanged Coin Nerve/appearance suffix.
void requireInit(Coin&,const JMapInfoIter&);
void afterInitCore(Coin&);
void configurePose(Coin&,const JMapInfoIter&);
void applyPoseGravity(Coin&);
void appear(Coin&);
void calcBaseMtx(Coin&);
bool requestGet(Coin&,HitSensor* sender,HitSensor* receiver,const Nerve& got);
void noticeGet(Coin&);
}
