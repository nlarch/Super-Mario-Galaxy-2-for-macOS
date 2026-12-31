#pragma once
class StarPiece;
class StarPieceFollowGroup;
class ScenePlayingResult;
namespace NativeOriginalStageComposition {
// The existing scene Context owns two parents and twelve distinct physical
// children. Nothing here creates a Director pool member or generated-host ticket.
void beginSourceFollowChildConstruction(StarPieceFollowGroup&,unsigned ordinal);
void adoptSourceFollowChild(StarPieceFollowGroup&,unsigned ordinal,StarPiece&);
void finishSourceFollowChildConstruction(StarPieceFollowGroup&,unsigned ordinal,const StarPiece&);
// Used immediately around the real setFollowPlayerAndAppear call.
void beginSourceFollowChildActivation(StarPieceFollowGroup&,unsigned ordinal,StarPiece&);
void finishSourceFollowChildActivation(StarPieceFollowGroup&,unsigned ordinal,const StarPiece&);
// Probe pointer identity before SDK fields; false only for a foreign pointer.
// A matched stale, wrong-phase or wrong-thread record is a refusal, not fallback.
bool sourceFollowChildInitializing(const StarPiece*);
bool sourceFollowChildCurrent(const StarPiece*);
void requireSourceFollowChildCurrent(const StarPiece*);
// Backend source collection transaction, separate from every generated host.
// The begin returns false only for a foreign pointer. Native gotByPlayer is
// still the actual counter/sound/Director path and must execute exactly once.
bool tryBeginSourceFollowStarTouch(StarPiece&);
const StarPiece* sourceFollowStarTouchExecuting();
void markSourceFollowStarAward(const ScenePlayingResult&,const StarPiece&);
void finishSourceFollowStarTouch(StarPiece&,bool actualGotByPlayer);
}
