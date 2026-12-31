#pragma once
#include "NativeCompositionSwingActionWatcher.hpp"
namespace NativeOriginalStageComposition {
// Teardown authority only: exact Context pointer, SDI/generation/thread and saved
// message identities. No live Avatar/scene-message lease or owner dereference.
bool sourceSwingActionWatcherRetiring(const SourceSwingActionWatcher*,const EarthenPipeSceneBinding&);
}
