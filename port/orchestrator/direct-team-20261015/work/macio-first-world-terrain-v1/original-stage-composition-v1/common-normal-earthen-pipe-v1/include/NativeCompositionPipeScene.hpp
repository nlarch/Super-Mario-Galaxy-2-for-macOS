#pragma once
#include "NativeSceneMessages.hpp"
class SceneDataInitializer;
namespace NativeOriginalStageComposition {
struct EarthenPipeSceneBinding {
 const SceneDataInitializer* initializer=nullptr;
 unsigned long long generation=0;
 NativeSceneMessages::SceneToken messages;
};
// Actual SDI context, owner thread, stage generation and live message epoch.
// No borrowed SDK owner may be dereferenced before this validation.
EarthenPipeSceneBinding requireEarthenPipeScene();
bool earthenPipeSceneCurrent(const EarthenPipeSceneBinding&);
// Called at the real source Coin init boundary, after its existing capability
// guard; lazy creation of the one scene NameObj, without reading Mario here.
void ensureSourceCoinFollowPass();
bool sourceCoinFollowPassReady(const EarthenPipeSceneBinding&);
// Real existing owner only; initialized by native initAfterPlacement.
void pauseSourceCoinFollowPass(const EarthenPipeSceneBinding&);
void resumeAndClearSourceCoinFollowPass(const EarthenPipeSceneBinding&);
}
