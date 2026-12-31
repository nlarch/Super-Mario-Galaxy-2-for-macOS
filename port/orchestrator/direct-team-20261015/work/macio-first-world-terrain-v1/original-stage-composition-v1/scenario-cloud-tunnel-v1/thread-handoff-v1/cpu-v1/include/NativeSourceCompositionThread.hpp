#pragma once
// PRECODE PROPOSAL ONLY: no implementation or execution capability is published here.
class Scene;
class GameSystemSceneController;
struct OSThread;
namespace NativeOriginalStageComposition {
struct EarthenPipeSceneBinding;
void sealSourceCompositionInitialization(const Scene&,const GameSystemSceneController&,const EarthenPipeSceneBinding&);
void adoptSourceCompositionExecution(const Scene&,const GameSystemSceneController&,const EarthenPipeSceneBinding&);
void requireSourceCompositionExecution(const Scene&);
void beginSourceCompositionRetryRetirement(const Scene&,const GameSystemSceneController&);
bool sourceCompositionRetirementCurrent(const EarthenPipeSceneBinding&,const OSThread* capturedInitThread);
}
namespace NativeMarioFixture {
// Called at the genuine current Controller's two destruction scheduling/worker sites.
// Foreign Logo/menu/scenes preserve the exact parent path.
void releaseSourceCompositionForDestruction(const GameSystemSceneController&,const Scene*);
void adoptSourceCompositionDestruction(const GameSystemSceneController&,const Scene*);
}
