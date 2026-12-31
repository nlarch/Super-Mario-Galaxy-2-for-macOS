#pragma once
#include "NativeCompositionPipeScene.hpp"
namespace NativeOriginalStageComposition {
class SourceCoinFollowPass;
SourceCoinFollowPass* createSourceCoinFollowPass(const EarthenPipeSceneBinding&);
void invalidateSourceCoinFollowPass(SourceCoinFollowPass&);
bool initializedSourceCoinFollowPass(const SourceCoinFollowPass&);
void pauseActualSourceCoinFollowPass(SourceCoinFollowPass&);
void resumeAndClearActualSourceCoinFollowPass(SourceCoinFollowPass&);
}
