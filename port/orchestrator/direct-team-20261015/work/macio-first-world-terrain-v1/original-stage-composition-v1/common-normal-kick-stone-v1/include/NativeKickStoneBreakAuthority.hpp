#pragma once
class LiveActor;
namespace NativeCompositionKickStone {
// Phase/thread/gen/epoch before lookup/borrow; actual host, actual still-dead BreakModel,
// source arg0 false, live host and non-first source Break nerve before model.appear.
void requireSourceKickStoneBreakEmission(const LiveActor& actualHost,const LiveActor& actualBreakModel);
}
