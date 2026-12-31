#pragma once
class LiveActor;class JMapInfoIter;
namespace NativeCompositionYoshiItemRewards {
struct Binding;
Binding* beginPlacedRoot(LiveActor& actualRoot,const JMapInfoIter& actualPlacement);
Binding* beginAttachedFruit(LiveActor& actualChild,Binding& placedRoot,LiveActor& actualRoot);
void seal(Binding&,LiveActor& actualHost);
void requireCurrent(const Binding*,const LiveActor& actualHost);
void invalidate(Binding*&,const LiveActor& actualHost);
}
