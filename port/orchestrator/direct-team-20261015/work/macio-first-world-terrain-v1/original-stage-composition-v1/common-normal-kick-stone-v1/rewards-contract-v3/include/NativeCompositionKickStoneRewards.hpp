#pragma once
class LiveActor;class JMapInfoIter;
namespace NativeCompositionKickStoneRewards {
struct Binding;
Binding* begin(LiveActor& actualHost,const JMapInfoIter& actualPlacement);
void seal(Binding&,LiveActor& actualHost,LiveActor* actualBreakModel);
void requireCurrent(const Binding*,const LiveActor& actualHost);
// Only the source non-first Break branch; consume the single authority before native dispatch.
void emitBreakStarPiece(Binding&,LiveActor& actualHost,LiveActor& actualBreakModel);
void invalidate(Binding*&,const LiveActor& actualHost);
}
