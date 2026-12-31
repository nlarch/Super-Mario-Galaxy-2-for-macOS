#pragma once
class MapObjActor;class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Existing SDI Context owns four exact source actors/actual LOD witnesses.
void beginSourceAsteroidB(MapObjActor&,const JMapInfoIter&);
void finishSourceAsteroidB(const MapObjActor&);
// Compare pointer/POD identity before SDK fields. False only for foreign pointers;
// matched stale/wrong-thread/retired records refuse rather than legacy fallback.
bool sourceAsteroidBActorCurrent(const MapObjActor*);
// At the real LOD update: current first, then actual branch conditions; AvatarV5
// only on the branch that really reads player position. No fake distance/holder.
void requireSourceAsteroidBLodPlayerPosition(const MapObjActor*);
// Matching POD retirement works after active lease revocation. Ordinary kill
// does not retire the actor/LOD role and permits genuine reappearance.
void retireSourceAsteroidB(const MapObjActor*);
}
