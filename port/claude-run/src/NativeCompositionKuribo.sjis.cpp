#include <cstdlib>
#include <cstdio>
#include "NativeCompositionGenerated.hpp"
#include "NativeStageKuriboBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeMarioRestart.hpp"
#include "NativeSceneMessages.hpp"
#include "NativeOriginalKuribo.hpp"
#include "NativeKuriboInteraction.hpp"
#include "KuriboProfile.hpp"
#include "Game/Enemy/Kuribo.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SystemUtil.hpp"
#include <revolution/os.h>
#include <cstdlib>
namespace NativeCompositionGenerated {
namespace {
void need(bool v,const char* why){if(!v&&std::getenv("PETARI_DIAG_PLACEMENT")){std::fprintf(stderr,"[diag-kuribo] %s\n",why);return;}if(!v){OSPanic(__FILE__,__LINE__,"composition Kuribo: %s",why);std::abort();}}
void phase(){need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual scene owner/thread/generation phase before SDK/Profile");}
}
void bindKuribo(Kuribo& a,const JMapInfoIter& row){
 phase();NativeOriginalStageComposition::requirePlacement();
 NativeOriginalStageComposition::KuriboBindingFields fields;
 need(NativeOriginalStageComposition::inspectScenarioKuribo(row,fields)==NativeOriginalStageComposition::KuriboBindingStatus::Qualified,"unsupported original Kuribo source tuple");
 preflightKuriboReservation(fields.placementId);
 need(!a.mNativeG2Profile,"duplicate native Kuribo bind");
 auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken token;
 need(objects&&objects->mMessageHolder&&NativeSceneMessages::sceneToken(*objects->mMessageHolder,token)==NativeSceneMessages::Status::Ok&&token.epoch,"actual live scene-message token");
 auto life=NativeMarioFixture::observeLifecycle();need(life.stable&&life.generation&&life.actorPresent&&life.init2Returned,"actual Mario generation before native enemy init");
 auto* root=MR::getStageDataHolder();auto* mh=MR::getMarioHolder();auto* mario=mh?mh->getMarioActor():nullptr;
 need(root&&mario&&MR::isPlayerElementModeNormal()&&MR::getPlacedZoneId(row)==6,"actual late native zone/avatar provenance");
 need(MR::receiveArchive("/ObjectData/Kuribo.arc"),"native queue archive must be received before ResourceHolder, no fallback mount");
 need(NativeOriginalKuribo::bindProfile(a,row,*root,*mario,life.generation)==NativeOriginalKuribo::Status::Bound,"real whole Kuribo Profile binding failed");
 reserveKuribo(*a.mNativeG2Profile,fields.placementId);
}
void finishKuribo(NativeOriginalKuribo::Profile& p){
 phase();requireKuriboProfile(&p);sealKuribo(p);
 need(NativeKuriboInteraction::prepare(p)==NativeKuriboInteraction::Status::Configured,"real native Kuribo interaction preparation failed");
}
}
