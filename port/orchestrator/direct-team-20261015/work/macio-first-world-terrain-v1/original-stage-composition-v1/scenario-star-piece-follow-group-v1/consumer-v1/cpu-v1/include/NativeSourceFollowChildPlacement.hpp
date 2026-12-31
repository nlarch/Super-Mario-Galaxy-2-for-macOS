#pragma once
class StarPiece;
namespace NativeOriginalStageComposition {
// Only called by the genuine static child's initAfterPlacement, not during
// construction. Requires actual controller AfterPlacement/init-thread scope.
void finishSourceFollowChildPlacement(const StarPiece&);
}
