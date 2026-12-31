#pragma once
class LiveActor;
class JMapInfoIter;
namespace NativeCompositionPlantRewards {
class Binding;
// References point to actual durable PlantMember fields; never stand-in counters.
struct Member { LiveActor* actor; bool* hasItem; bool* canEmit; };
// Actual source group init, after raw profile validation and BEFORE declareCoin/declareStarPiece.
// Returns scene-owned registration for this exact actual actor. Quota may be zero.
Binding* begin(LiveActor& group,const JMapInfoIter&,int quota,bool star);
// AFTER source native declaration and actual member init; seals genuine HostInfo and member identity.
void finish(Binding&,LiveActor& group,const Member*,unsigned count);
// Must validate input phase/thread/generation/scene/message epoch before borrowing binding/member/SDK.
void requireCurrent(const Binding*,const LiveActor& group);
// Only the exact sealed live member with true hasItem AND canEmit may emit one source item.
// CoinPop(group,member.position,1), or StarPiece(group,member.position,1,10,40,false).
// Actor caller clears its hasItem flag after this call, following the source sequence.
void emit(Binding&,LiveActor& group,LiveActor& member);
// No SDK/member borrowing when invalidated; does not delete or kill scene-owned children.
void invalidate(Binding*,const LiveActor& group);
}
