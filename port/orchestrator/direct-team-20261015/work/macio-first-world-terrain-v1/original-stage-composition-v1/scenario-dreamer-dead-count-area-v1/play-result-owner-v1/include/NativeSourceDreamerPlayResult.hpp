#pragma once
class GameSequenceDirector;
class GameDataTemporaryInGalaxy;
class GameSystemSceneController;
namespace NativeSourceDreamerPlayResult {
// Only the genuine SequenceDirector constructor allocates this native-derived owner.
GameDataTemporaryInGalaxy* createSequenceOwnedPlayResult(const GameSequenceDirector&);
// First fixed source-stage request, before controller destination mutations; no scene lease.
void resetBeforeFirstSourceStage(const GameSystemSceneController&);
// Real typed fields 84 and 70, with current SDI authority before native-owner borrows.
bool sourcePadModeIsDreamer();
bool sourceMissPostCondition();
// Adopted source ++word70 and clearPad84 only. NOT the complete clearAfterMiss tail.
void advanceAttemptAndClearPadBeforeRetry(const GameSystemSceneController&);
}
