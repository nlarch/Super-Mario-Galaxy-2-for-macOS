#pragma once
class Coin; class JMapInfoIter; class HitSensor; class Nerve;
namespace NativeOriginalTakobo { class Profile; }
namespace NativeHudData { class SceneResult; }
namespace NativeTakoboRewards {
enum class Status : unsigned { Preparing,Prepared,WrongOwner,WrongEpoch,WrongPhase,WrongDeclaration,WrongPool,MissingResource,AlreadyPrepared };
Status begin(NativeOriginalTakobo::Profile&,NativeHudData::SceneResult&);
Status finish(NativeOriginalTakobo::Profile&);
}
