#pragma once
class StarPiece;
namespace NativeOriginalStageComposition {
// After matched current identity, at the real runtime position/frame read.
// Distinct from Current, which remains valid for safe pre-Avatar lifecycle.
void requireSourceFollowChildPlayerFrame(const StarPiece*);
}
