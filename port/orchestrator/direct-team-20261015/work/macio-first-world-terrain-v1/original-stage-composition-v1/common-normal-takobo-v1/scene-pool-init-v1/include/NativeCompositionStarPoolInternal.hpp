#pragma once
class StarPiece;
namespace NativeCompositionStarPool {
// No gameplay authority. These routes exist only for the native pool constructor transaction.
bool requested();
void preflightMember(StarPiece&);
}
