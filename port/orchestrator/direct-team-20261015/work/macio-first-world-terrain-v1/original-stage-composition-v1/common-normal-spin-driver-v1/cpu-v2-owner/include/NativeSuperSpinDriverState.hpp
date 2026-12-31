#pragma once
#include "NativeSceneMessages.hpp"
#include "Game/Util/BaseMatrixFollowTargetHolder.hpp"
#include <JSystem/JAudio2/JAISound.hpp>
class SuperSpinDriver;
class TalkMessageCtrl;
class AudSoundNameConverter;
class JKRArchive;
namespace NativeOriginalStageComposition {class SupportPlayOwner;}
struct NativeSuperSpinDriverState {
 explicit NativeSuperSpinDriverState(SuperSpinDriver&,const JMapInfoIter&);
 ~NativeSuperSpinDriverState();
 void validate() const;
 void requireNormalPlayer(const LiveActor* = nullptr) const;
 void sound(SuperSpinDriver&,const char* object,const char* trigger) const;
 void csSound(const char*,const char*) const;
 TalkMessageCtrl* talk=nullptr;
 TPos3f followMatrix;
 BaseMatrixFollowValidateDelegator<SuperSpinDriver>* followValidator=nullptr;
 int cooldown=0;
 bool shortMotion=false;
 NativeSceneMessages::SceneToken messages;
 JKRArchive* actionArchive=nullptr;
 const AudSoundNameConverter* converter=nullptr;
 struct Sound {const char* object=nullptr;const char* trigger=nullptr;const char* label=nullptr;int type=-1;JAISoundID id;};
 Sound sounds[15];
 NativeOriginalStageComposition::SupportPlayOwner* supportPlay=nullptr;
};
void nativeSpinRequire(bool,const char*);
