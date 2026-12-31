#pragma once
class LiveActor;
namespace NativeCompositionKickStone {
// Phase/thread/gen/epoch before any actor/SDK borrow; exact placed KickStone and actual targets.
void requireSourceKickStoneTarget(const LiveActor& actualKickStone);
}
