#include "NativeScenarioTakoboProviderLedger.hpp"
#include "NativeTakoboRuntime.hpp"
#include "NativeTakoboInk.hpp"
#include "NativeTakoboInkContact.hpp"
#include "NativeStageTakoboBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "NativeSourceSupportBorrow.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeMarioRestart.hpp"
#include "Game/Enemy/Takobo.hpp"
#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/LiveActor/ActorAnimKeeper.hpp"
#include "Game/LiveActor/ActorStateKeeper.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LightUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/StarPointerUtil.hpp"
#include "Game/Util/SystemUtil.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <revolution/os.h>
#include <cmath>
#include <cstring>
namespace NativeOriginalTakobo {
void require(bool b,const char* why){if(!b)OSPanic(__FILE__,__LINE__,"original Takobo: %s",why);}
namespace {
bool equal(const char* a,const char* b){return a&&b&&!std::strcmp(a,b);}
NativeSceneMessages::SceneToken currentToken(){
 require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual SDI owner/thread/generation phase before token SDK reads");
 auto* objects=MR::getGameSystemObjHolder();auto* messages=objects?objects->mMessageHolder:nullptr;
 NativeSceneMessages::SceneToken token;
 require(messages&&NativeSceneMessages::sceneToken(*messages,token)==NativeSceneMessages::Status::Ok&&token.epoch,"current scene messages token missing");return token;
}
void requireToken(const NativeSceneMessages::SceneToken& token){
 const auto actual=currentToken();require(actual.owner==token.owner&&actual.epoch==token.epoch,"stale scene message owner/epoch before Profile borrow");
}
ResourceHolder* receiveModel(const char* path,const char* model){
 require(MR::receiveArchive(path),"native queue archive must be received before ResourceHolder (no fallback mount)");
 auto* holder=MR::createAndAddResourceHolder(model);require(holder,"actual model resource holder missing");return holder;
}
void initComponents(LiveActor& a,const JMapInfoIter& row,bool ink){
 require(!a.mModelManager&&!a.mBinder&&!a.mSensorKeeper&&!a.mStageSwitchCtrl,"actor initialized twice");
 MR::initDefaultPos(&a,row);
 a.initModelManagerWithAnm(ink?"TakoHeiInk":"Takobo",nullptr,false);
 // The native keyed executor requires the real model before registration.
 MR::connectToSceneEnemy(&a);
 if(!ink){MR::initLightCtrl(&a);MR::initActorLightInfoLightType(&a,1);}
 a.initEffectKeeper(0,ink?"TakoHeiInk":"Takobo",false);
 a.initBinder(ink?50.0f:80.0f,ink?0.0f:80.0f,0);
 if(!ink)MR::initStarPointerTarget(&a,110.0f,TVec3f(0,80,0));
 a.initSound(ink?1:4,false);
 MR::setClippingTypeSphere(&a,300.0f);
 if(!ink)MR::setGroupClipping(&a,row,32);
 a.initHitSensor(ink?1:2);
 MR::addHitSensorEnemy(&a,"Body",ink?8:32,ink?50.0f:80.0f,TVec3f(0.0f,ink?0.0f:70.0f,0.0f));
 if(!ink)MR::addHitSensorEnemyAttack(&a,"Attack",8,50.0f,TVec3f(0,70,0));
 MR::initShadowFromCSV(&a,"Shadow");
 if(!ink){
  require(!MR::useStageSwitchWriteDead(&a,row)&&!a.mStageSwitchCtrl,"absent source Dead switch must stay absent");
  // Other source InitSwitch entries are x or Awake=-1. No SW_SLEEP alias.
  require(a.mAnimKeeper&&a.mAnimKeeper->mActor==&a&&a.mAnimKeeper->mNumInfo==13,"real native ActorAnimKeeper13 required");
  a.mAnimKeeper->start("Takobo");
 }else{
  // Exact ActionFlag default row: o CalcGravity/o InvalidateClipping; Wait all '-'.
  MR::onCalcGravity(&a);MR::invalidateClipping(&a);
 }
}
}
Profile::Profile(Takobo& a):actor(a){
 NativeOriginalStageComposition::requirePlacement();
 auto life=NativeMarioFixture::observeLifecycle();require(life.stable&&life.generation&&life.init2Returned&&life.actorPresent,"actual Mario lifecycle not adopted before native Takobo");generation=life.generation;
 scene=currentToken();support=&NativeOriginalStageComposition::requireSourceSupportPlayOwner();
 require(NativeOriginalStageComposition::sourceSupportBorrowValid(support,scene)&&!support->active(),"real source SupportPlay owner must be inactive");
 root=MR::getStageDataHolder();auto* mh=MR::getMarioHolder();mario=mh?mh->getMarioActor():nullptr;
 require(root&&root->mZoneID==0&&equal(root->_A8,"IslandFleetGalaxy")&&mario&&MR::isPlayerElementModeNormal(),"actual root/normal Mario required before Takobo init");
}
Profile::~Profile(){NativeOriginalStageComposition::retireSourceScenarioTakoboProfile(this);releaseInkHolder(ink);ink=nullptr;initialized=false;}
void Profile::requireCurrent(const char* why)const{
 (void)NativeOriginalStageComposition::sourceScenarioTakoboProfileCurrent(this); // Pointer/POD before fields for the matched new role; foreign Common retains its old fences.
 require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual SDI owner/thread/generation phase before Profile fields");
 requireToken(scene);
 require(NativeOriginalStageComposition::sourceSupportBorrowValid(support,scene),why);
 require(!support->active(),"active SupportPlay outside normal source profile");
 require(MR::getStageDataHolder()==root&&MR::getMarioHolder()&&MR::getMarioHolder()->getMarioActor()==mario&&MR::isPlayerElementModeNormal(),"normal avatar/root identity changed");
 require(actor.mNativeG2Profile==this&&!target.requested,"exact Takobo Profile/Yoshi target required");
}
namespace {
void initScenario(Takobo& actor,const JMapInfoIter& row){
 NativeOriginalStageComposition::ScenarioTakoboFields fields;
 require(NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row)&&NativeOriginalStageComposition::inspectScenarioTakobo(row,fields)==NativeOriginalStageComposition::ScenarioTakoboStatus::DataQualified,"authentic source family variant before init effects");
 require(!fields.generatorProtocolUnproven,"R4 generator protocol unresolved before actor/Profile init effects");
 NativeOriginalStageComposition::beginSourceScenarioTakobo(actor,row);
 require(!actor.mNativeG2Profile,"duplicate Scenario Takobo Profile");
 auto* p=new Profile(actor);require(p,"Scenario Profile allocation");actor.mNativeG2Profile=p;
 NativeOriginalStageComposition::bindSourceScenarioTakoboProfile(*p); // Real producer reservation before models/Ink/declarations.
 p->requireCurrent("source Scenario actor init");
 p->mainResource=receiveModel("/ObjectData/Takobo.arc","Takobo");
 p->inkResource=receiveModel("/ObjectData/TakoHeiInk.arc","TakoHeiInk");
 require(attachExactTables(*p->mainResource,false,p->mainTables)==TableStatus::Matched&&attachExactTables(*p->inkResource,true,p->inkTables)==TableStatus::Matched,"exact Scenario Takobo/Ink CSV required");
 require(parseSourceItems(p->mainTables.item,p->items),"source Scenario ItemGenerator table mismatch");
 initComponents(actor,row,false);require(MR::getResourceHolder(&actor)==p->mainResource,"actual Scenario model identity differs");
 declareItems(*p);prepareSounds(*p);
 p->home=actor.mPosition;MR::calcFrontVec(&actor._90,&actor);TVec3f up;MR::calcUpVec(&up,&actor);actor.mGravity=-up;
 p->axisFront=fields.args[1]!=0;p->direction=false;
  if(p->axisFront)MR::calcFrontVec(&p->axis,&actor);else MR::calcSideVec(&p->axis,&actor);
  p->speed=fields.args[2]==-1?5.0f:static_cast<float>(fields.args[2]);p->range=static_cast<float>(fields.args[3]);
 p->ink=createInkHolder(*p);require(p->ink&&p->inkCount==2,"two distinct Scenario Ink children required");
 actor.mScaleController=new AnimScaleController(nullptr);require(actor.mScaleController,"Scenario AnimScale allocation");
 initializeNerves(*p);
 p->bindState=new WalkerStateBindStarPointer(&actor,actor.mScaleController);require(p->bindState,"Scenario SupportFreeze state missing");
 actor.mSpine->initStateKeeper(1);p->bindState->init();actor.mSpine->mStateKeeper->addState(p->bindState,nerve(State::SupportFreeze),"SupportFreeze");
 p->target.host=&actor;p->target.joint=MR::getJointMtx(&actor,"Center");p->target.offset.zero();require(p->target.joint,"Scenario actual Center joint required");
 p->initialized=true;actor.makeActorAppeared();
 NativeOriginalStageComposition::finishSourceScenarioTakobo(actor);
 OSReport("[native-stage-takobo-scenario-init] actor=%p profile=%p row=%d id=%d variant=%u view=%d rawGenerator=%d sourceArg0Fire=0 ink=2\n",&actor,p,row.mIndex,fields.placementId,unsigned(fields.variant),fields.viewGroup,fields.generatorId);
}
}
void init(Takobo& actor,const JMapInfoIter& row){
 if(NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row)){initScenario(actor,row);return;}
 require(!actor.mNativeG2Profile,"duplicate source Takobo Profile");
 NativeOriginalStageComposition::TakoboBindingFields fields;
 require(NativeOriginalStageComposition::inspectCommonTakobo(row,fields)==NativeOriginalStageComposition::TakoboBindingStatus::Qualified,"unqualified original Takobo placement");
 auto* p=new Profile(actor);require(p,"Profile allocation");actor.mNativeG2Profile=p;p->requireCurrent("source actor init");
 require(MR::getPlacedZoneId(row)==0&&row.mIndex==4,"late native placement owner differs");
 p->mainResource=receiveModel("/ObjectData/Takobo.arc","Takobo");
 p->inkResource=receiveModel("/ObjectData/TakoHeiInk.arc","TakoHeiInk");
 require(attachExactTables(*p->mainResource,false,p->mainTables)==TableStatus::Matched&&attachExactTables(*p->inkResource,true,p->inkTables)==TableStatus::Matched,"exact source Takobo/Ink CSV required");
 require(parseSourceItems(p->mainTables.item,p->items),"source ItemGenerator Count default1/table mismatch");
 initComponents(actor,row,false);require(MR::getResourceHolder(&actor)==p->mainResource,"actual model resource identity differs");
 declareItems(*p);prepareSounds(*p);
 p->home=actor.mPosition;MR::calcFrontVec(&actor._90,&actor);TVec3f up;MR::calcUpVec(&up,&actor);actor.mGravity=-up;
 MR::calcSideVec(&p->axis,&actor);p->axisFront=false;p->direction=false;p->range=200.0f;
 p->ink=createInkHolder(*p);require(p->ink&&p->inkCount==2,"two real source projectiles required");
 actor.mScaleController=new AnimScaleController(nullptr);require(actor.mScaleController,"AnimScale allocation");
 initializeNerves(*p);
 p->bindState=new WalkerStateBindStarPointer(&actor,actor.mScaleController);require(p->bindState,"native SupportFreeze state missing");
 actor.mSpine->initStateKeeper(1);p->bindState->init();actor.mSpine->mStateKeeper->addState(p->bindState,nerve(State::SupportFreeze),"SupportFreeze");

 p->target.host=&actor;p->target.joint=MR::getJointMtx(&actor,"Center");p->target.offset.zero();require(p->target.joint,"actual Center joint required");
 p->initialized=true;actor.makeActorAppeared();
 OSReport("[native-stage-takobo-init] actor=%p profile=%p source=0/Common/ObjInfo/4 id=160 binder=80/80 sensors=Body/Attack ink=2 itemDefaultCount=1\n",&actor,p);
}
InkBinding bindInkOwner(Profile& p){p.requireCurrent("Ink binding");return {&p,p.scene};}
void requireInkActor(const InkBinding& binding,const LiveActor& actor){
 requireToken(binding.scene);require(binding.profile,"missing Ink Profile");auto& p=*binding.profile;p.requireCurrent("Ink lifetime/source owner");
 require(p.inkActors[0]==&actor||p.inkActors[1]==&actor,"projectile not one of source holder2");
}
void initializeInkActor(const InkBinding& binding,LiveActor& actor){
 requireToken(binding.scene);require(binding.profile,"missing Ink init Profile");auto& p=*binding.profile;p.requireCurrent("Ink init owner");
 require(p.inkCount<2&&p.inkActors[0]!=&actor&&p.inkActors[1]!=&actor,"duplicate/excess source Ink");
 p.inkActors[p.inkCount++]=&actor;JMapInfoIter noPlacement;
 initComponents(actor,noPlacement,true);require(MR::getResourceHolder(&actor)==p.inkResource,"source Ink model resource identity differs");
}
void inkDeathReaction(const InkBinding& b,LiveActor& a){requireInkActor(b,a);reaction(*b.profile,a,"\x94\x6a\x89\xf3",true);}
void inkInvincibleReaction(const InkBinding& b,LiveActor& a){requireInkActor(b,a);reaction(*b.profile,a,"\x96\xb3\x93\x47\x83\x7d\x83\x8a\x83\x49\x94\x6a\x89\xf3",true);}
void requireInkPlayerContact(const InkBinding& b,const LiveActor& a,const HitSensor* sender,const HitSensor* receiver){
 requireInkActor(b,a);auto& p=*b.profile;
 require(sender&&sender->mHost==&a&&sender==a.getSensor("Body")&&sender->mType==ATYPE_ENEMY,"exact source Ink Body sender required");
 require(receiver&&receiver->mHost==p.mario&&receiver->mType==ATYPE_PLAYER&&(receiver==p.mario->getSensor("body")||receiver==p.mario->getSensor("dummy")),"Unsupported Ink contact: only actual normal Mario body/dummy admitted");
}

}
