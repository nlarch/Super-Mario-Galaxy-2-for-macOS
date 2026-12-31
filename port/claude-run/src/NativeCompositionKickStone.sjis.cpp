#include <cstdlib>
#include "NativeCompositionKickStone.hpp"
#include "NativeStageKickStoneBinding.hpp"
#include "NativeCompositionKickStoneRewards.hpp"
#include "NativeKickStoneTargetAuthority.hpp"
#include "NativeKickStoneBreakAuthority.hpp"
#include "NativeCompositionSupportTicoKickStone.hpp"
#include "NativeCompositionAvatarLickBoundary.hpp"
#include "NativeCompositionAvatarBoundary.hpp"
#include "NativeCompositionPipeScene.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "ExactKickStoneTables.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/Map/HitInfo.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/AudioLib/AudAnmSoundObject.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/System/ResourceInfo.hpp"
#include "Game/Util.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <revolution/os.h>
#include <cstring>
#include <cstdio>
#include <initializer_list>
namespace NativeOriginalKuribo::Detail {bool exactTable(const void*,unsigned,const unsigned char*,unsigned,JMapInfo&);}
namespace NativeCompositionKickStone {
namespace {
void need(bool value,const char* reason){if(!value)OSPanic(__FILE__,__LINE__,"source KickStone: %s",reason);}
void phase(){need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual source owner thread before any borrow");}
class KickStone;
class BreakModel;
struct LockOnTarget {
 LiveActor* actor;MtxPtr matrix;TVec3f offset;bool flag;
 LockOnTarget(LiveActor& a,const TVec3f& v):actor(&a),matrix(nullptr),offset(v),flag(false){}
};
struct Record {
 KickStone* actor=nullptr;BreakModel* breakModel=nullptr;bool constructingBreak=false;
 LockOnTarget* lockOnWitness=nullptr;StarPointerTarget* starPointerWitness=nullptr;
 NativeOriginalStageComposition::EarthenPipeSceneBinding scene;
};
Record registered;
Record& record(const LiveActor* actor);
class KickStone final:public LiveActor {
public:
 explicit KickStone(const char* name):LiveActor(name){frame.identity();}
 ~KickStone() override;
 void init(const JMapInfoIter&) override;
 void initAfterPlacement() override;
 void control() override;
 void calcAndSetBaseMtx() override;
 bool receiveMessage(u32,HitSensor*,HitSensor*) override;
 bool receiveMsgApart(HitSensor*,HitSensor*) override;
 bool receiveMsgPlayerAttack(u32,HitSensor*,HitSensor*) override;
 bool receiveMsgEnemyAttack(u32,HitSensor*,HitSensor*) override;
 bool receiveOtherMsg(u32,HitSensor*,HitSensor*) override;
 void exeWait();
 void exeMove();
 void exeBreak();
 void exeDead();
 void initSourceActor(const JMapInfoIter&);
 bool canReceive()const;
 void normalContact(const HitSensor*,const HitSensor*)const;
 NativeCompositionKickStoneRewards::Binding* rewards=nullptr;
 BreakModel* breakModel=nullptr;
 bool coin=false;LockOnTarget* lockOn=nullptr;float sourceAngle=0.0f;
 bool sourceFlag=false,invertProjection=false,noProjection=false,axesReady=false;
 TVec3f up=TVec3f(0,1,0),front=TVec3f(0,0,1),spinAxis=TVec3f(0,0,1),savedPosition=TVec3f(0);
 TPos3f frame;
 JMapInfo actorTable,sensorTable,shadowTable,itemTable,reactionTable;
 struct Item{const char* action=nullptr;const char* info=nullptr;const char* joint=nullptr;int count=1;bool enabled=true;};
 Item items[3];
 struct Reaction{const char* name=nullptr;const char* sound=nullptr;const char* effect=nullptr;const char* rumble=nullptr;const char* camera=nullptr;float strength=0;int stopFrames=0;const char* stopFlag=nullptr;};
 Reaction reactions[2];
};
class BreakModel final:public LiveActor {
public:
 BreakModel(KickStone&,const char* sourceDisplayName,const char* model,MtxPtr,const char* action);
 void init(const JMapInfoIter&) override;
 void appear() override;
 bool receiveMessage(u32,HitSensor*,HitSensor*) override;
 bool receiveMsgApart(HitSensor*,HitSensor*) override;
 void calcAndSetBaseMtx() override;
 void exeWait();
 void exeBreak();
 void initSourceActor(const char* model);
 KickStone& parent;MtxPtr actualMatrix;const char* actualAction;
 JMapInfo actorTable;
};
Record& record(const LiveActor* actor){
 phase();need(actor,"null actor");
 need(registered.actor&&registered.actor==actor,"foreign or uninitialized placed KickStone identity");
 need(NativeOriginalStageComposition::earthenPipeSceneCurrent(registered.scene),"stale SDI/generation/message epoch before SDK");
 return registered;
}
void current(const KickStone& actor){record(&actor);NativeCompositionKickStoneRewards::requireCurrent(actor.rewards,actor);}
void current(const BreakModel& actor){
 phase();need(registered.actor&&registered.breakModel==&actor,"foreign BreakModel before parent borrow");
 record(registered.actor);current(*registered.actor);
 need(&actor.parent==registered.actor&&(registered.actor->breakModel==&actor||(registered.constructingBreak&&!registered.actor->breakModel)),"actual source BreakModel relationship or synchronous constructor capability");
}
void exactTable(ResourceHolder& holder,const char* name,const unsigned char* bytes,unsigned size,JMapInfo& out){
 auto* file=holder.mFileInfoTable->findFileInfo(name);
 need(file&&NativeOriginalKuribo::Detail::exactTable(file->mResource,file->_4,bytes,size,out),"exact original CSV via native JMap/table leaf");
}
void KickStone::initSourceActor(const JMapInfoIter& row){
 phase();need(!mModelManager&&!mSensorKeeper&&!mBinder&&!mStageSwitchCtrl,"duplicate core initialization");
 need(MR::receiveArchive("/ObjectData/KickStone.arc"),"real collector receive before ResourceHolder fallback");
 auto* holder=MR::createAndAddResourceHolder("KickStone.arc");need(holder&&holder->mFileInfoTable,"actual original resource holder");
 using namespace Exact;
 exactTable(*holder,"InitActor.bcsv",initactor,sizeof(initactor),actorTable);
 exactTable(*holder,"InitSensor.bcsv",initsensor,sizeof(initsensor),sensorTable);
 exactTable(*holder,"Shadow.bcsv",shadow,sizeof(shadow),shadowTable);
 exactTable(*holder,"ItemGenerator.bcsv",itemgenerator,sizeof(itemgenerator),itemTable);
 exactTable(*holder,"ActorHitReactionCtrl.bcsv",actorhitreactionctrl,sizeof(actorhitreactionctrl),reactionTable);
 for(const char* name:{"InitSwitch.bcsv","InitCollision.bcsv","InitScale.bcsv","ActorAnimCtrl.bcsv","ActionFlag.bcsv","ActionFlagCtrl.bcsv","PadAndCameraCtrl.bcsv","ActorParam.bcsv","ActionScreenBlurCtrl.bcsv","ActionFootPrintCtrl.bcsv","ActionBgmCtrl.bcsv"})
  need(!holder->mFileInfoTable->findFileInfo(name),"foreign source suffix unsupported before init effects");
 MR::initDefaultPos(this,row);
 initModelManagerWithAnm("KickStone",nullptr,false);
 // Source Model/ActionKeeper item construction: three enabled empty entries, genuine maxima zero.
 need(itemTable.getNumEntries()==3,"three source item entries");
 const char* actions[]={"\x83\x71\x83\x62\x83\x67","\x93\xa5\x82\xdd","\x83\x88\x83\x62\x83\x56\x81\x5b\x90\x48\x82\xd7\x82\xe9"};
 for(int i=0;i<3;++i){
  JMapInfoIter entry(&itemTable,i);auto& item=items[i];
  need(entry.getValue("ActionName",&item.action)&&entry.getValue("ItemInfoName",&item.info)&&entry.getValue("JointName",&item.joint)&&entry.getValue("Count",&item.count),"source item fields");
  need(item.action&&item.info&&item.joint&&!std::strcmp(item.action,actions[i])&&!*item.info&&!*item.joint&&item.count==1&&item.enabled,"actual source zero maximum, not fabricated quota0 host");
 }
 need(reactionTable.getNumEntries()==2,"source reaction records");
 for(int i=0;i<2;++i){
  auto& r=reactions[i];JMapInfoIter entry(&reactionTable,i);
  need(entry.getValue("ReactionName",&r.name)&&r.name,"actual source reaction identity");
  need(reactionTable.getValueFast(i,1,&r.effect)&&reactionTable.getValueFast(i,2,&r.strength)&&
   reactionTable.getValueFast(i,3,&r.sound)&&reactionTable.getValueFast(i,4,&r.rumble)&&
   reactionTable.getValueFast(i,5,&r.camera)&&reactionTable.getValueFast(i,6,&r.stopFrames)&&
   reactionTable.getValueFast(i,7,&r.stopFlag),"actual source reaction metadata fields");
  need(r.effect&&r.sound&&r.rumble&&r.camera&&r.stopFlag&&!*r.effect&&!*r.sound&&!*r.rumble&&!*r.camera&&
   r.strength==0.0f&&r.stopFrames==0&&!std::strcmp(r.stopFlag,"o"),"bounded reaction metadata, no empty-to-NULL assumption");
 }
 MR::tryStartAllAnim(this,"KickStone");
 MR::connectToSceneEnemy(this);
 // Empty Light/Rail data skips their source helpers; clipping radius is still source300.
 initEffectKeeper(0,"KickStone",false);
 initBinder(60.0f,60.0f,8);
 MR::initStarPointerTarget(this,70.0f,TVec3f(0));initSound(4,false);MR::setClippingTypeSphere(this,300.0f);
 initHitSensor(1);MR::addHitSensorEnemy(this,"Body",8,70.0f,TVec3f(0,60,0));
 MR::initShadowFromCSV(this,"Shadow");
}
KickStone::~KickStone(){
 NativeCompositionKickStoneRewards::invalidate(rewards,*this);
 if(registered.actor==this)registered={};
}
namespace NrvKick {
 NEW_NERVE(Wait,KickStone,Wait);
 NEW_NERVE(Move,KickStone,Move);
 NEW_NERVE(BreakAttack,KickStone,Break);
 NEW_NERVE(BreakMove,KickStone,Break);
 NEW_NERVE(Dead,KickStone,Dead);
}
namespace NrvBreakModel {NEW_NERVE(Wait,BreakModel,Wait);NEW_NERVE(Break,BreakModel,Break);}
void actionSound(KickStone&,const char* trigger);
void projectToMap(TVec3f& resultUp,KickStone& actor,bool invert){
 current(actor);MR::calcGravity(&actor);
 TVec3f direction(actor.mGravity);
 if(invert)direction=-resultUp;
 const TVec3f ray=direction*300.0f;
 const TVec3f start=actor.mPosition-direction*50.0f;
 TVec3f hit(0);Triangle triangle;
 if(MR::getFirstPolyOnLineToMapExceptActor(&hit,&triangle,start,ray,&actor)){
  actor.mPosition.set(hit);resultUp.set(*triangle.getFaceNormal());
 }
}
void KickStone::init(const JMapInfoIter& row){
 record(this);need(!rewards&&!breakModel,"duplicate source init");
 auto* root=MR::getStageDataHolder();auto* owner=root?root->findPlacedStageDataHolder(row):nullptr;
 NativeOriginalStageComposition::KickStoneFields fields;
 need(owner&&NativeOriginalStageComposition::inspectKickStone(*owner,row,fields)==NativeOriginalStageComposition::KickStoneStatus::Qualified,"exact current original placement");
 rewards=NativeCompositionKickStoneRewards::begin(*this,row);
 initSourceActor(row);
 need(MR::receiveArchive("/ObjectData/KickStoneBreak.arc"),"real native collector Break archive before fallback");
 // Source tryCreateBreakModel constructs and initWithoutIter's the child BEFORE storing mBreakModel.
 need(!registered.breakModel&&!registered.constructingBreak,"duplicate source Break allocation");
 registered.constructingBreak=true;
 const unsigned n=std::strlen(mName)+std::strlen("Break")+std::strlen("\x81\x69\x81\x6a")+1;
 char* name=new char[n];need(name,"source durable scene-heap child name");
 std::snprintf(name,n,"\x25\x73\x81\x69\x25\x73\x81\x6a",mName,"Break");
 auto* child=new BreakModel(*this,name,"KickStoneBreak",frame.toMtxPtr(),"Break");
 need(child&&registered.breakModel==child,"actual source BreakModel");
 child->initWithoutIter();breakModel=child;registered.constructingBreak=false;
 PSMTXCopy(getBaseMtx(),frame.toMtxPtr());savedPosition.set(mPosition);
 MR::getJMapInfoArg0NoInit(row,&coin);need(!coin,"qualified source Star profile");
 MR::declareStarPiece(this,1);
 MR::getJMapInfoArg1NoInit(row,&invertProjection);MR::getJMapInfoArg2NoInit(row,&noProjection);
 need(!invertProjection&&!noProjection,"exact original ctor-preserving bools");
 const int sector=MR::getRandom(0,6);
 MR::rotateMtxLocalYDegree(getBaseMtx(),sector*(360.0f/6.0f));
 MR::calcFrontVec(&front,this);MR::calcUpVec(&up,this);axesReady=true;
 lockOn=new LockOnTarget(*this,TVec3f(0,100,0));need(lockOn,"actual typed source lock-on record");
 registered.lockOnWitness=lockOn;registered.starPointerWitness=mStarPointerTarget;
 int awake=42;need(row.getValue("SW_AWAKE",&awake)&&awake==-1,"source awake absence returns before listener");
 initNerve(&NrvKick::Wait::sInstance);
 MR::tryRegisterDemoCast(this,row);MR::offBind(this);makeActorAppeared();
 NativeCompositionKickStoneRewards::seal(*rewards,*this,breakModel);
}
void KickStone::initAfterPlacement(){current(*this);if(!noProjection)projectToMap(up,*this,invertProjection);}
void KickStone::control(){
 current(*this);
 if(isNerve(&NrvKick::Wait::sInstance)){
  need(lockOn&&lockOn==registered.lockOnWitness&&lockOn->actor==this,"real source lock-on before Lick point");
  (void)NativeCompositionAvatarBoundary::tryYoshiLick(); // Actual noEE4 branch returns before target read/write.
 }
}
void KickStone::calcAndSetBaseMtx(){
 current(*this);need(axesReady,"source axes captured during init before matrix consumption");
 TVec3f adjustedFront(front),cross;
 cross.cross(adjustedFront,up);
 if(MR::isNearZero(cross)){
  MtxPtr old=getBaseMtx();TVec3f side(old[0][0],old[1][0],old[2][0]);adjustedFront.cross(side,up);
 }
 TPos3f matrix;matrix.identity();MR::makeMtxUpFrontPos(&matrix,up,adjustedFront,mPosition);MR::setBaseTRMtx(this,matrix);
 PSMTXCopy(getBaseMtx(),frame.toMtxPtr());
 if(isNerve(&NrvKick::BreakMove::sInstance)||isNerve(&NrvKick::BreakAttack::sInstance)||isNerve(&NrvKick::Dead::sInstance))
  MR::setMtxTrans(frame.toMtxPtr(),savedPosition.x,savedPosition.y,savedPosition.z);
}
void KickStone::exeWait(){current(*this);(void)NativeCompositionSupportTicoBoundary::tryAttachToKickStoneTarget(*this);}
void KickStone::exeMove(){
 current(*this);
 // This state is reachable only via positive source YoshiStartTongue; no such transport is admitted.
 need(false,"Unsupported positive Yoshi Move state before effects");
}
void KickStone::exeBreak(){
 current(*this);
 if(MR::isFirstStep(this)){
  actionSound(*this,"Break");MR::tryRumblePadVeryWeak(this,0);
  if(isNerve(&NrvKick::BreakAttack::sInstance))MR::stopScene(3);
  MR::stopBck(this);MR::startAction(this,"Break");savedPosition.set(mPosition);
  projectToMap(up,*this,false);MR::forceDeleteEffect(this,"KickStoneLight");MR::invalidateShadowAll(this);MR::zeroVelocity(this);
 }else{
  if(breakModel){
   need(!coin,"unadmitted Coin branch before source dispatch");
   NativeCompositionKickStoneRewards::emitBreakStarPiece(*rewards,*this,*breakModel);
   breakModel->appear();
  }
  setNerve(&NrvKick::Dead::sInstance);
 }
}
void KickStone::exeDead(){
 current(*this);
 if(!MR::isNoBind(this)){
  if(MR::isBinded(this)){MR::zeroVelocity(this);MR::offBind(this);}
  else MR::addVelocityToGravity(this,1.0f);
 }
}
bool KickStone::canReceive()const{
 current(*this);return isNerve(&NrvKick::Wait::sInstance)||isNerve(&NrvKick::Move::sInstance);
}
void KickStone::normalContact(const HitSensor* sender,const HitSensor* receiver)const{
 current(*this);
 need(receiver&&receiver==getSensor("Body")&&receiver->mHost==this&&receiver->mType==ATYPE_ENEMY,"actual native semantic Enemy Body");
 auto* holder=MR::getMarioHolder();auto* mario=holder?holder->getMarioActor():nullptr;
 need(mario&&MR::isPlayerElementModeNormal()&&sender&&sender->mHost==mario&&sender->mType==ATYPE_PLAYER&&
  (sender==mario->getSensor("body")||sender==mario->getSensor("dummy")),"Unsupported foreign/element/Yoshi/Support positive contact before effect");
}
bool KickStone::receiveMessage(u32 msg,HitSensor* sender,HitSensor* receiver){
 current(*this);return LiveActor::receiveMessage(msg,sender,receiver);
}
bool KickStone::receiveMsgApart(HitSensor*,HitSensor*){
 current(*this);need(false,"Unsupported native APART contact before inherited sensor mutation");return false;
}
bool KickStone::receiveMsgPlayerAttack(u32 msg,HitSensor* sender,HitSensor* receiver){
 if(!canReceive())return false;
 if(MR::isMsgPlayerTrample(msg)||MR::isMsgPlayerHipDrop(msg)||MR::isMsgPlayerSpinAttack(msg)){
  normalContact(sender,receiver);setNerve(&NrvKick::BreakAttack::sInstance);return true;
 }
 // Source HitAll is not the G1 predicate namespace. Unqualified positive transports stay outside.
 if(MR::isMsgPlayerHitAll(msg)||MR::isMsgStarPieceAttack(msg)){
  current(*this);need(false,"Unsupported HitAll/StarPiece positive transport before source effects");
 }
 return false;
}
bool KickStone::receiveMsgEnemyAttack(u32 msg,HitSensor*,HitSensor*){
 if(!canReceive())return false;
 if(MR::isMsgExplosionAttack(msg))need(false,"Unsupported foreign enemy-explosion emitter before source effects");
 return false;
}
bool KickStone::receiveOtherMsg(u32 msg,HitSensor* sender,HitSensor* receiver){
 if(!canReceive())return false;
 if(MR::isMsgPlayerKick(msg)){normalContact(sender,receiver);setNerve(&NrvKick::BreakAttack::sInstance);return true;}
 // No Yoshi/Support emitter/transport is admitted; native ordinary false traffic retains source false.
 return false;
}
BreakModel::BreakModel(KickStone& sourceParent,const char* display,const char* model,MtxPtr matrix,const char* action)
 :LiveActor(display),parent(sourceParent),actualMatrix(matrix),actualAction(action){
 phase();record(&sourceParent);current(sourceParent);
 need(registered.constructingBreak&&!registered.breakModel&&!sourceParent.breakModel&&matrix==sourceParent.frame.toMtxPtr()&&
  model&&!std::strcmp(model,"KickStoneBreak")&&action&&!std::strcmp(action,"Break"),"actual synchronous source Break constructor");
 registered.breakModel=this;
 if(actualMatrix)mPosition.set(actualMatrix[0][3],actualMatrix[1][3],actualMatrix[2][3]);else mPosition.set(parent.mPosition);
 initSourceActor(model);
}
void BreakModel::initSourceActor(const char* model){
 current(*this);
 need(MR::receiveArchive("/ObjectData/KickStoneBreak.arc"),"actual Break collector receive before RHM");
 auto* holder=MR::createAndAddResourceHolder("KickStoneBreak.arc");need(holder&&holder->mFileInfoTable,"actual Break ResourceHolder");
 exactTable(*holder,"InitActor.bcsv",Exact::break_initactor,sizeof(Exact::break_initactor),actorTable);
 for(const char* file:{"InitSensor.bcsv","Shadow.bcsv","InitSwitch.bcsv","InitCollision.bcsv","InitScale.bcsv","ItemGenerator.bcsv",
  "ActorAnimCtrl.bcsv","ActionFlag.bcsv","ActionFlagCtrl.bcsv","ActorHitReactionCtrl.bcsv","PadAndCameraCtrl.bcsv","ActorParam.bcsv"})
  need(!holder->mFileInfoTable->findFileInfo(file),"foreign Break suffix before source init effects");
 // DefaultPos=x preserves constructor matrix translation; native model precedes keyed executor.
 initModelManagerWithAnm(model,nullptr,false);MR::tryStartAllAnim(this,model);MR::connectToSceneEnemy(this);
 initEffectKeeper(0,"KickStoneBreak",false);MR::setClippingTypeSphere(this,300.0f);
 // Data='x' for Sound/Binder: the numeric Sound4 is not an enable. No ModelObj Sound8/Effect8.
 need(!mSoundObject&&!mBinder&&!mSensorKeeper&&!mStageSwitchCtrl,"source disabled Break services remain genuinely absent");
}
void BreakModel::init(const JMapInfoIter&){
 current(*this);MR::invalidateClipping(this);initNerve(&NrvBreakModel::Wait::sInstance);makeActorDead();
}
void BreakModel::appear(){
 current(*this);need(!registered.constructingBreak&&parent.breakModel==this,"finished source Break appearance");
 if(actualMatrix)mPosition.set(actualMatrix[0][3],actualMatrix[1][3],actualMatrix[2][3]);else mPosition.set(parent.mPosition);
 LiveActor::appear();setNerve(&NrvBreakModel::Break::sInstance);
}
bool BreakModel::receiveMessage(u32 msg,HitSensor* sender,HitSensor* receiver){
 current(*this);return LiveActor::receiveMessage(msg,sender,receiver);
}
bool BreakModel::receiveMsgApart(HitSensor*,HitSensor*){
 current(*this);need(false,"Unsupported native APART BreakModel contact before inherited sensor mutation");return false;
}
void BreakModel::calcAndSetBaseMtx(){
 current(*this);
 if(actualMatrix){
  mPosition.set(actualMatrix[0][3],actualMatrix[1][3],actualMatrix[2][3]);MR::setBaseTRMtx(this,actualMatrix);
 }else LiveActor::calcAndSetBaseMtx();
}
void BreakModel::exeWait(){} // Exact source Wait execute is BLR, no fake service response.
void BreakModel::exeBreak(){
 current(*this);if(MR::isFirstStep(this))MR::startAction(this,actualAction);
 if(MR::isActionEnd(this))kill();
}
void actionSound(KickStone& actor,const char* trigger){
 current(actor);need(trigger&&!std::strcmp(trigger,"Break"),"only explicit source KickStone Break action sound");
 need(actor.mSoundObject&&actor.mSoundObject->mNumHandles==4,"actual native Sound4 emitter");
 auto* archive=MR::receiveArchive("/AudioRes/Info/ActionSound.arc");need(archive,"resident real original ActionSound");
 auto* data=archive->getResource("ActionSound.bcsv");need(data&&archive->getResSize(data)==528928,"original ActionSound member");
 JMapInfo table;need(table.attach(data)&&table.getNumEntries()==6380,"original ActionSound table");
 int found=0;
 for(int i=0;i<table.getNumEntries();++i){
  JMapInfoIter row(&table,i);const char* object=nullptr;const char* action=nullptr;
  need(row.getValue("ObjName",&object)&&row.getValue("TriggerName",&action)&&object&&action,"actual audio identity fields");
  if(std::strcmp(object,"KickStone")||std::strcmp(action,trigger))continue;
  const char* label=nullptr;const char* joint=nullptr;
  need(i==914&&row.getValue("SoundLabel",&label)&&row.getValue("JointName",&joint)&&label&&joint&&!*joint&&
   !std::strcmp(label,"SE_OJ_SMALL_STONE_BREAK"),"exact source Break cue/native owner");
  const char* keys[]={"TriggerType","SoundType","StartFrame","EndFrame","PitchChangeType","VolumeChangeType"};
  const int values[]={-1,0,0,-1,-1,-1};
  for(unsigned j=0;j<6;++j){int v=42;need(row.getValue(keys[j],&v)&&v==values[j],"source audio type/frame defaults");}
  for(const char* key:{"PitchChangeArg1","PitchChangeArg2","PitchChangeArg3","PitchChangeArg4","VolumeChangeArg1","VolumeChangeArg2","VolumeChangeArg3","VolumeChangeArg4"}){
   float v=1;need(row.getValue(key,&v)&&v==0,"source audio args");
  }
  need(++found==1,"unique source audio row");auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();need(converter,"real sound converter");
  JAISoundID id=converter->getSoundID(label);need(static_cast<u32>(id)!=0xffffffffu,"real source sound ID");MR::startSound(&actor,id,-1,-1);
 }
 need(found==1,"actual source Break cue present");
 // OjStarPieceBurst row915 is NOT called here. Source Director emits on the first real StarPiece.
}
} // private whole classes
void requireSourceKickStoneTarget(const LiveActor& actor){
 auto& r=record(&actor);const auto& a=*r.actor;current(a);
 need(a.lockOn&&a.lockOn==r.lockOnWitness&&a.lockOn->actor==&actor&&a.lockOn->matrix==nullptr&&
  a.lockOn->offset.x==0.0f&&a.lockOn->offset.y==100.0f&&a.lockOn->offset.z==0.0f&&!a.lockOn->flag,
  "actual source lock-on owned/witnessed record");
 need(a.mStarPointerTarget&&a.mStarPointerTarget==r.starPointerWitness,"actual native StarPointerTarget constructor witness");
}
void requireSourceKickStoneBreakEmission(const LiveActor& actor,const LiveActor& model){
 auto& r=record(&actor);const auto& a=*r.actor;current(a);
 need(!r.constructingBreak&&a.breakModel&&a.breakModel==&model&&r.breakModel==&model,"actual finished source BreakModel");
 need(!a.coin&&a.mSpine&&(a.isNerve(&NrvKick::BreakAttack::sInstance)||a.isNerve(&NrvKick::BreakMove::sInstance))&&!MR::isFirstStep(&a),
  "source non-first Break Star branch");
 need(!MR::isDead(&a)&&MR::isDead(&model),"source live host/dead BreakModel before model appear");
}
NameObj* create(const char* name){
 phase();NativeOriginalStageComposition::requirePlacement();
 const auto scene=NativeOriginalStageComposition::requireEarthenPipeScene();
 if(std::getenv("PETARI_DIAG_PLACEMENT"))registered={};
 need(NativeOriginalStageComposition::earthenPipeSceneCurrent(scene)&&!registered.actor,"current sole placed KickStone factory before allocation");
 auto* actor=new KickStone(name);need(actor,"actual source KickStone allocation");
 registered.actor=actor;registered.scene=scene;return actor;
}
} // NativeCompositionKickStone
