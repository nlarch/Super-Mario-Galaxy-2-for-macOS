#pragma once
#include "NativeSourceCompositionThread.hpp"
namespace NativeCompositionThreadInternal {
enum class Point { Seal, Adopt, Running, RetryPrepare, RetryCommit, DestroyRelease, DestroyAdopt, Retired };
}
namespace NativeMarioFixture {
void requireCompositionThreadPoint(const Scene&,const GameSystemSceneController&,const NativeOriginalStageComposition::EarthenPipeSceneBinding&,NativeCompositionThreadInternal::Point);
void publishCompositionThreadPoint(const Scene&,NativeCompositionThreadInternal::Point);
}
namespace NativeOriginalStageComposition {
void transitionSourceCompositionDestruction(const Scene&,const GameSystemSceneController&,bool acquire);
}
