#pragma once
#include "NativeCompositionPipeScene.hpp"
namespace NativeOriginalStageComposition {
class SourceSwingActionWatcher;
// Provider owns the whole source NameObj; actual scene NameObjHolder/heap owns its lifetime.
SourceSwingActionWatcher* createSourceSwingActionWatcher(const EarthenPipeSceneBinding&);
void invalidateSourceSwingActionWatcher(SourceSwingActionWatcher&);
bool queryActualSourceSwingActionWatcher(const SourceSwingActionWatcher&);
// Consumer alone owns the actual typed Context slot and early POD/scene authority.
void ensureSourceSwingActionWatcher();
bool sourceSwingActionPulse(const EarthenPipeSceneBinding&);
bool sourceSwingActionWatcherCurrent(const SourceSwingActionWatcher*,const EarthenPipeSceneBinding&);
}
