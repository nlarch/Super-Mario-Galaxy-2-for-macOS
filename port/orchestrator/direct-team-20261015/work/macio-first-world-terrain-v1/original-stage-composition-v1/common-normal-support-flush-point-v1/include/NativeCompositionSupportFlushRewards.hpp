#pragma once
class LiveActor;class JMapInfoIter;
namespace NativeCompositionSupportFlushRewards {
class Binding;
// Reserve one exact original host before init/declaration effects; no emission authority.
Binding* begin(LiveActor&,const JMapInfoIter&);
// Prove source declareStar3 and completed dead actor init, current owner/group/generation.
void finish(Binding&,LiveActor&);
void requireCurrent(const Binding*,const LiveActor&);
// Destruction/teardown only; not ordinary kill/makeActorDead.
void invalidate(Binding*,const LiveActor&);
}
