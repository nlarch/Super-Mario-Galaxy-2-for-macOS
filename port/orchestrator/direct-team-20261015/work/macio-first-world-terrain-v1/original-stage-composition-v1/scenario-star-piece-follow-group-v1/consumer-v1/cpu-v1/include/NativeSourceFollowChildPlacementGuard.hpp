#pragma once
#include "NativeSourceFollowChildPlacement.hpp"
class StarPiece;
namespace NativeOriginalStageComposition {
// Called BEFORE the native tail can read actor fields; opens one matching
// Pending tail. finishSourceFollowChildPlacement consumes it after real return.
void requireSourceFollowChildPlacementTail(const StarPiece*);
}
