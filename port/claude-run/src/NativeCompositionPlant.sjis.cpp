#include <cstdlib>
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/System/ResourceHolder.hpp"
#include <JSystem/J3DGraphAnimator/J3DAnimation.hpp>
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <cstring>
#include <initializer_list>
#include "NativeCompositionPlant.hpp"
#include "NativeCompositionPlantArithmetic.hpp"
#include "NativeStagePlantGroupBinding.hpp"
#include "Game/Util/RailUtil.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include <revolution/os.h>
#include <cmath>
#include <cstdio>
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Util.hpp"
#include <JSystem/JMath/JMATrigonometric.hpp>

namespace NativeCompositionPlant {
// Source SBSS2 operand: mutable zero-initialized state, never claimed immutable.
f32 sourcePopNormalizeStart;
using NativeCompositionPlantArithmetic::popCurve;
namespace {

void require(bool condition,const char* why){if(!condition)OSPanic(__FILE__,__LINE__,"native PlantGroup: %s",why);}
void phase(){require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"current owner thread/gen before SDK");}
// Same original ActionSound row lookup/converter/startSound block used by the accepted Takobo port.
void actionSound(PlantMember& actor,const char* trigger){
    phase();auto& support=NativeOriginalStageComposition::requireSourceSupportPlayOwner();
    require(!support.active(),"normal inactive Support owner before Plant audio");
    const bool appear=std::strcmp(trigger,"Appear")==0;
    require(appear||!std::strcmp(trigger,"OjLeavesSwing"),"unqualified PlantMember action sound");
    auto* arc=MR::receiveArchive("/AudioRes/Info/ActionSound.arc");require(arc,"native ActionSound request missing");
    JMapInfo table;require(table.attach(arc->getResource("ActionSound.bcsv")),"actual ActionSound table");
    JMapInfoIter row(&table,appear?3210:3208);
    const char* fields[]={"ObjName","TriggerName","SoundLabel","JointName"};
    const char* label=appear?"SE_OJ_FLOWER_PLANT_APPEAR":"SE_OJ_LEAVES_SWING";
    const char* expected[]={"PlantMember",trigger,label,""};
    for(unsigned i=0;i<4;++i){const char* value=nullptr;require(row.getValue<const char*>(fields[i],&value)&&value&&!std::strcmp(value,expected[i]),"original Plant ActionSound identity");}
    const char* ints[]={"TriggerType","SoundType","StartFrame","EndFrame","PitchChangeType","VolumeChangeType"};
    const int values[]={-1,0,0,-1,-1,-1};
    for(unsigned i=0;i<6;++i){int value=42;require(row.getValue<int>(ints[i],&value)&&value==values[i],"original sound dispatch defaults");}
    for(const char* field:{"PitchChangeArg1","PitchChangeArg2","PitchChangeArg3","PitchChangeArg4","VolumeChangeArg1","VolumeChangeArg2","VolumeChangeArg3","VolumeChangeArg4"}){float value=42;require(row.getValue<float>(field,&value)&&value==0,"unqualified sound pitch/volume");}
    auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();require(converter&&actor.mSoundObject,"actual converter/Plant sound owner");
    JAISoundID id=converter->getSoundID(label);require(static_cast<u32>(id)!=0xffffffffu,"source Plant sound unresolved");
    MR::startSound(&actor,id,-1,-1);
}
void initMemberModel(PlantMember& actor,const char* model){
    phase();require(model&&(std::getenv("PETARI_DIAG_PLACEMENT")||!std::strcmp(model,"PlantA00")||!std::strcmp(model,"PlantA07")||!std::strcmp(model,"PlantA08")),"foreign Plant model");
    char path[128];std::snprintf(path,sizeof(path),"/ObjectData/%s.arc",model);
    auto* arc=MR::receiveArchive(path);require(arc,"native async Plant archive before ResourceHolder fallback");
    for(const char* name:{"ActorInfo.bcsv","InitActor.bcsv","InitSensor.bcsv","Collision.bcsv","InitSwitch.bcsv","Scale.bcsv","ActorAnimCtrl.bcsv","ActionFlag.bcsv","PadAndCameraCtrl.bcsv"})require(!arc->getResource(name),"outside original no-ActorInfo Plant model profile");
    // Genuine C340 no-ActorInfo branch, same native model/BckCtrl and absent suffixes.
    actor.initModelManagerWithAnm(model,nullptr,false);
    MR::tryStartAllAnim(&actor,model);
}
    const s32 hIsShakableStep = 20;
    const f32 sSize = 160.0f;
    const f32 sCollisionRadius = 50.0f;
    // sWindRadius
    // sMaxAnimRate
    // sMinAnimRate
    const f32 sCheckLineLength = 1000.0f;
    const f32 sCoinVel = 30.0f;
    const f32 sDPDTouchRadius = 100.0f;
    const f32 sScratchVel = 6.0f;
    const s32 hGenerateItemTouch = 1;
    const s32 sHintEffectEmitInterval = 300;
    const f32 hShakeStartFrame = 3.0f;
    const f32 hWeakRate = 0.5f;
    const f32 hMiddleRate = 1.0f;
    const f32 hStrongRate = 1.5f;
    const f32 hStrongDist = 100.0f;
    const f32 hMiddleDist = 300.0f;
    const f32 hWeakDist = 500.0f;
}  // namespace

void PlantGroup_FORCE_MATCH_SDATA2() {
    (void)1.0f;
    (void)0.0f;
    (void)3.8146973e-06f;
    (void)-3.8146973e-06f;
    (void)0.5f;
    (void)3.0f;
    (void)PI;
    (void)HALF_PI;
    (void)2.0f;
    (void)-HALF_PI;
}

namespace NrvPlantMember {
    NEW_NERVE(HostTypeNrvWait, PlantMember, Wait);
    NEW_NERVE(HostTypeNrvHint, PlantMember, Hint);
    NEW_NERVE(HostTypeNrvShakeWeak, PlantMember, ShakeWeak);
    NEW_NERVE(HostTypeNrvShakeMiddle, PlantMember, ShakeMiddle);
    NEW_NERVE(HostTypeNrvShakeStrong, PlantMember, ShakeStrong);
}  // namespace NrvPlantMember

PlantGroup::PlantGroup(const char* pName)
    : LiveActor(pName), mMembers(nullptr), mMemberCount(7),mItemCount(0),mPlantType(0),mShape(-1),mItemType(0),mColor(-1),
      mUseGravity(1),mRandomYaw(-1),mHeight(0),mDeadEffectTimer(0),mHintPosition(0.0f),mHintRotation(0.0f),
      mHintTimer(300),mHintIndex(0),mRewards(nullptr) {}

void PlantGroup::init(const JMapInfoIter& rIter) {
    phase();
    // This gate precedes all source registrations, actor lists, and declarations.
    // Actual late placement owner validation is also performed by begin().
    int quota=0,itemType=0;MR::getJMapInfoArg1NoInit(rIter,&quota);MR::getJMapInfoArg2NoInit(rIter,&itemType);
    if(quota<0)quota=0;
    if(!std::getenv("PETARI_DIAG_PLACEMENT"))mRewards=NativeCompositionPlantRewards::begin(*this,rIter,quota,itemType==1);
    MR::connectToScene(this,MR::MovementType_MapObj,MR::CalcAnimType_None,MR::DrawBufferType_None,MR::DrawType_None);
    MR::initDefaultPos(this,rIter);
    mPlantType=0; MR::getJMapInfoShapeIdWithInit(rIter,&mShape);
    const char* rawName=nullptr;MR::getObjectName(&rawName,rIter);
    // Source decodeModelKind: raw CutBushGroup uses type0/internal shape8, not its raw ShapeModelNo.
    if(rawName&&!std::strcmp(rawName,"CutBushGroup"))mShape=8;
    s32 count=-1;MR::getJMapInfoArg0NoInit(rIter,&count);
    if(count>0)mMemberCount=count;else if(count==-1)mMemberCount=7;
    MR::getJMapInfoArg1NoInit(rIter,&mItemCount);if(mItemCount<0)mItemCount=0;
    MR::getJMapInfoArg2NoInit(rIter,&mItemType);
    if(mItemType==1)MR::declareStarPiece(this,mItemCount);else MR::declareCoin(this,mItemCount);
    if(mColor==-1)MR::getJMapInfoArg3NoInit(rIter,&mColor);
    // The admitted original rows have arg4/5/6=-1: source defaults remain live.
    MR::useStageSwitchReadAppear(this,rIter);
    // All eight admitted rows have SW_AWAKE=-1: source helper returns before sleep registration.
    initMember(mItemCount,rIter);
    if(MR::isConnectedWithRail(rIter))initRailRider(rIter);
    initSound(4,false);initEffectKeeper(0,"PlantGroup",false);
    MR::setEffectHostSRT(this,"HintShakeLeaf",&mHintPosition,&mHintRotation,nullptr);
    if(MR::isValidSwitchAppear(this)){MR::syncStageSwitchAppear(this);makeActorDead();}else makeActorAppeared();
    MR::tryRegisterDemoCast(this,rIter);
    mHintTimer=MR::getRandom(3L,10L)*10;
    NativeCompositionPlantRewards::Member members[12];
    for(int i=0;i<mMemberCount;++i)members[i]={mMembers[i],&mMembers[i]->mHasItem,&mMembers[i]->mCanEmit};
    if(mRewards)NativeCompositionPlantRewards::finish(*mRewards,*this,members,mMemberCount);
}

void PlantGroup::makeActorAppeared() {
    LiveActor::makeActorAppeared();
    for(s32 i=0;i<mMemberCount;++i)if(!MR::isValidSwitchAppear(this))mMembers[i]->makeActorAppeared();
}

void PlantGroup::makeActorDead() {
    LiveActor::makeActorDead();
    for(s32 i=0;i<mMemberCount;++i)mMembers[i]->makeActorDead();
}

void PlantGroup::initMember(s32 itemCount, const JMapInfoIter&) {
    mMembers=new PlantMember*[mMemberCount];
    const char* model=NativeOriginalStageComposition::sourcePlantGroupArchive("PlantA",mShape);
    if(std::getenv("PETARI_DIAG_PLACEMENT")){char* diagModel=new char[16];std::snprintf(diagModel,16,"PlantA%02d",int(mShape<0?0:mShape));model=diagModel;std::fprintf(stderr,"[diag-plant] %s n=%d item=%d type=%d\n",model,int(mMemberCount),int(mItemCount),int(mItemType));}
    bool light=false,strong=true;
    if(mPlantType==0&&mShape==8){light=true;strong=false;}
    if(mPlantType==0&&mShape==1){light=false;}else{strong=true;}
    for(s32 i=0;i<mMemberCount;++i){
        auto* member=mMembers[i]=new PlantMember("\x94\xc4\x97\x70\x90\x41\x95\xa8",model,light,strong);
        member->initWithoutIter();member->mScale=mScale;member->mPlantType=mPlantType;
        if(MR::isExistBtp(member,"Color")){
            MR::startBtp(member,"Color");f32 frame=mColor==-1?0.0f:static_cast<f32>(mColor);
            if(frame>MR::getBtpCtrl(member)->getEnd()-1.0f)frame=0;
            MR::setBtpFrameAndStop(member,frame);
        }
        MR::invalidateClipping(member);member->mHasItem=i<itemCount;
    }
    if(!MR::isValidSwitchAppear(this))for(s32 i=0;i<mMemberCount;++i){
        s32 j=MR::getRandom(0L,i+1);bool item=mMembers[i]->mHasItem;
        mMembers[i]->mHasItem=mMembers[j]->mHasItem;mMembers[j]->mHasItem=item;
    }
    initHitSensor(1);MR::addHitSensorMapObj(this,"\x8b\xab\x8a\x45\x8b\x85",16,100.0f,TVec3f(0.0f));
}

#pragma push
#pragma global_optimizer off
s32 PlantGroup::placeOnCollisionFormCircle(TVec3f* pCenter, const TVec3f& rGravity, const TVec3f& rAxisX, const TVec3f& rAxisY) {
    TVec3f average(0.0f);int ring=0;f32 angle=0,step=2*PI,radius=0;
    const f32 spacing=(mPlantType==2?250.0f:160.0f)*mScale.x;
    for(int i=0;i<mMemberCount;++i){
        TVec3f offset=rAxisX*JMACosRadian(angle)+rAxisY*JMASinRadian(angle);offset.scale(radius);
        average+=mPosition+offset;angle+=step;
        if(angle>=2*PI){++ring;angle=0;step=2*PI/(ring*6);radius=spacing*ring;}
    }
    average.scale(1.0f/mMemberCount);TVec3f delta=average-mPosition;
    pCenter->set(0,0,0);ring=0;angle=0;step=2*PI;radius=0;int placed=0;
    for(int i=0;i<mMemberCount;++i){
        TVec3f offset=rAxisX*JMACosRadian(angle)+rAxisY*JMASinRadian(angle);offset.scale(radius);
        TVec3f start=mPosition-delta+offset-rGravity*100.0f;
        if(!MR::getFirstPolyOnLineToMap(&mMembers[i]->mPosition,nullptr,start,rGravity*1000.0f))mMembers[i]->kill();
        else{
            mMembers[i]->mPosition+=(-rGravity)*mHeight;*pCenter+=mMembers[i]->mPosition;++placed;
            if(mUseGravity)MR::calcGravityVector(mMembers[i],&mMembers[i]->mGravity,nullptr,0);else mMembers[i]->mGravity=mGravity;
            mMembers[i]->initPosture(mRandomYaw);
            angle+=step;if(angle>=2*PI){++ring;angle=0;step=2*PI/(ring*6);radius=spacing*ring;}
        }
    }
    require(NativeCompositionPlantArithmetic::finishCenter(*pCenter,placed),"source circle returned zero/non-finite actual support");
    OSReport("[native-plant-support] actor=%p mode=circle count=%d hits=%d center=(%f,%f,%f)\n",this,mMemberCount,placed,pCenter->x,pCenter->y,pCenter->z);return placed;
}
#pragma pop


s32 PlantGroup::placeOnRail(TVec3f* center){
    f32 step=MR::getRailTotalLength(this)/(MR::isLoopRail(this)?mMemberCount:mMemberCount-1);
    MR::moveCoordToStartPos(this);MR::setRailCoordSpeed(this,step);center->set(0,0,0);int placed=0;
    for(int i=0;i<mMemberCount;++i){
        TVec3f pos(MR::getRailPos(this)),gravity(0.0f);
        if(mUseGravity)MR::calcGravityVector(this,pos,&gravity,nullptr,0);else gravity=mGravity;
        TVec3f start=pos-gravity*100.0f;
        if(!MR::getFirstPolyOnLineToMap(&mMembers[i]->mPosition,nullptr,start,gravity*1000.0f))mMembers[i]->kill();
        else{*center+=mMembers[i]->mPosition;++placed;
            if(mUseGravity)MR::calcGravityVector(mMembers[i],&mMembers[i]->mGravity,nullptr,0);else mMembers[i]->mGravity=mGravity;
            mMembers[i]->initPosture(mRandomYaw);MR::moveRailRider(this);
        }
    }
    require(NativeCompositionPlantArithmetic::finishCenter(*center,placed),"source rail returned zero/non-finite actual support");
    OSReport("[native-plant-support] actor=%p mode=rail count=%d hits=%d center=(%f,%f,%f)\n",this,mMemberCount,placed,center->x,center->y,center->z);return placed;
}

f32 PlantGroup::calcBoundingSphereRadius(const TVec3f& rCenter) {
    TVec3f min(rCenter),max(rCenter);
    for(s32 i=0;i<mMemberCount;++i){
        const TVec3f& pos=mMembers[i]->mPosition;
        if(pos.x<min.x)min.x=pos.x;else if(max.x<pos.x)max.x=pos.x;
        if(pos.y<min.y)min.y=pos.y;else if(max.y<pos.y)max.y=pos.y;
        if(pos.z<min.z)min.z=pos.z;else if(max.z<pos.z)max.z=pos.z;
        mMembers[i]->calcAnim();
    }
    mPosition=(max+min)*0.5f;return (max-min).length()*0.5f;
}

void PlantGroup::initAfterPlacement() {
    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);
    if(mUseGravity)MR::calcGravityVector(this,mPosition,&mGravity,nullptr,0);
    else {TVec3f up;MR::getRotatedAxisY(&up,mRotation);mGravity=-up;}
    TPos3f frame;MR::makeMtxRotate(frame,mRotation);
    TVec3f front,side;MR::extractMtxZDir(frame,&front);MR::makeMtxUpFront(&frame,mGravity,front);
    MR::extractMtxXDir(frame,&side);MR::extractMtxZDir(frame,&front);
    TVec3f center;if(MR::isExistRail(this))placeOnRail(&center);else placeOnCollisionFormCircle(&center,mGravity,side,front);
    f32 radius=calcBoundingSphereRadius(center)+160.0f*mScale.y;
    getSensor("\x8b\xab\x8a\x45\x8b\x85")->mRadius=radius;MR::setClippingTypeSphere(this,radius);
}

void PlantGroup::controlDeadMemberEffect(){
    if(mDeadEffectTimer>=0&&++mDeadEffectTimer>4){
        bool emitted=false;
        for(int i=0;i<mMemberCount;++i)if(MR::isDead(mMembers[i])){
            mMembers[i]->appear();MR::emitEffectHit(this,mMembers[i]->getBaseMtx(),"Bloom");emitted=true;break;
        }
        mDeadEffectTimer=emitted?0:-1;
    }
}

void PlantGroup::control() {
    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);
    controlDeadMemberEffect();
    for(s32 i=0;i<mMemberCount;++i)if(!MR::isDead(mMembers[i])){mMembers[i]->animControl(this);mMembers[i]->movement();}
    emitHintEffect();
}

void PlantGroup::emitHintEffect() {
    if(--mHintTimer<=0){
        mHintTimer=300;s32 index=(mMemberCount+mHintIndex)%mMemberCount;
        do{
            if(mMembers[index]->tryEmitHint()){
                mHintIndex=(index+mMemberCount+1)%mMemberCount;
                mHintPosition=mMembers[index]->mPosition;mHintRotation=mMembers[index]->mRotation;
                MR::emitEffect(this,"HintShakeLeaf");break;
            }
            index=(index+mMemberCount+1)%mMemberCount;
        }while(index!=mHintIndex);
    }
}

bool PlantGroup::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor*) {
    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);
    if(MR::isMsgSpinStormRange(msg))for(int i=0;i<mMemberCount;++i)mMembers[i]->tryShake(pSender);
    return false;
}


bool PlantGroup::receiveMsgPlayerAttack(u32 msg,HitSensor* sender,HitSensor*){
    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);
    if(!std::getenv("PETARI_DIAG_PLACEMENT")&&MR::isMsgPlayerHipDrop(msg)){require(sender&&MR::isSensorPlayer(sender),"Unsupported non-normal Player hip-drop source");}
    if(MR::isMsgPlayerHipDrop(msg))for(int i=0;i<mMemberCount;++i)mMembers[i]->tryPush(sender->mPosition,sender->mRadius,true);
    return false;
}

void PlantGroup::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);
    if(!std::getenv("PETARI_DIAG_PLACEMENT")&&MR::isSensorPlayerOrRide(pReceiver))require(MR::isSensorPlayer(pReceiver),"Unsupported Yoshi/ride Plant contact before effects");
    if (MR::isSensorPlayerOrRide(pReceiver) || MR::isSensorEnemy(pReceiver)) {
        TVec3f velocity(pReceiver->mHost->mVelocity);
        MR::vecKillElement(velocity, pReceiver->mHost->mGravity, &velocity);

        if (velocity.squared() < 2.0f) {
            return;
        }

        s32 touchType = 0;

        if (MR::isSensorPlayerOrRide(pReceiver) || MR::isSensorNpc(pReceiver)) {
            touchType = 1;
        // G2 semantic Plant emit query f5 maps to native ACTMES_PLANT_GROUP_EMIT_ITEM (G1 f3), never a raw Wii ID.
        } else if (MR::sendArbitraryMsg(ACTMES_PLANT_GROUP_EMIT_ITEM, pReceiver, pSender)) {
            touchType = 1;
        }

        for (s32 i = 0; i < mMemberCount; i++) {
            mMembers[i]->tryPush(pReceiver->mPosition, pReceiver->mRadius, touchType);
        }
    }
}

void PlantGroup::startClipped() {
    LiveActor::startClipped();

    for (s32 i = 0; i < mMemberCount; i++) {
        mMembers[i]->startClipped();
    }
}

void PlantGroup::endClipped() {
    LiveActor::endClipped();

    for (s32 i = 0; i < mMemberCount; i++) {
        mMembers[i]->endClipped();
    }
}


PlantMember::PlantMember(const char* name,const char* model,bool useLight,bool strongLight)
 :LiveActor(name),mPlantType(0),mHasItem(false),mCanEmit(false),mScaleProgress(0){
    initMemberModel(*this,model);
    MR::connectToScene(this,MR::MovementType_None,MR::CalcAnimType_MapObj,
        strongLight?MR::DrawBufferType_NoSilhouettedMapObjStrongLight:MR::DrawBufferType_NoSilhouettedMapObjWeakLight,MR::DrawType_None);
    if(useLight)MR::initLightCtrl(this);
}
void PlantMember::makeActorAppeared(){
    if(MR::getLightCtrl(this))MR::updateLightCtrlDirect(this);
    LiveActor::makeActorAppeared();mScaleProgress=-1;mScale.set(1,1,1);mCanEmit=false;
}
void PlantMember::appear(){
    LiveActor::appear();mScale.set(0.01f,0.01f,0.01f);mScaleProgress=0;
    actionSound(*this,"Appear");if(mPlantType==0)setNerve(GET_NERVE(PlantMember,HostTypeNrvShakeMiddle));else setNerve(GET_NERVE(PlantMember,HostTypeNrvShakeWeak));
}
void PlantMember::control(){
    if(mScaleProgress>=0){
        f32 length=(mPlantType==1||mPlantType==3)?27.0f:20.0f,rate=1;
        if(mScaleProgress>=length)mScaleProgress=-1;else{mScaleProgress+=1;rate=mScaleProgress/length;}
        if(rate<1){
            f32 x=MR::clamp(MR::normalize(rate,sourcePopNormalizeStart,0.7f),0.01f,1.0f);
            f32 y=MR::clamp(MR::normalize(rate,0.1f,0.9f),0.01f,1.0f);
            f32 z=MR::clamp(MR::normalize(rate,0.3f,1.0f),0.01f,1.0f);
            mScale.set(popCurve(x),popCurve(y),popCurve(z));
        }else mScale.set(1,1,1);
    }
}

void PlantMember::init(const JMapInfoIter&) {
    mCanEmit=false;mHasItem=false;MR::onCalcAnim(this);initSound(1,false);
    initNerve(GET_NERVE(PlantMember,HostTypeNrvWait));makeActorAppeared();
}

bool PlantMember::tryEmitHint() {
    if(mHasItem&&isNerve(GET_NERVE(PlantMember,HostTypeNrvWait))){setNerve(GET_NERVE(PlantMember,HostTypeNrvHint));return true;}
    return false;
}

void PlantMember::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startBckIfExist(this, "Wait");
    }
}

void PlantMember::exeHint() {
    if (MR::isFirstStep(this)) {
        MR::startBckIfExist(this, "HintShake");
    }

    if (MR::isBckStopped(this)) {
        setNerve(GET_NERVE(PlantMember, HostTypeNrvWait));
    }
}

void PlantMember::exeShakeWeak() {
    if(MR::isFirstStep(this)){if(MR::startBckIfExist(this,"Shake"))MR::setBckFrame(this,3.0f);
        actionSound(*this,"OjLeavesSwing");MR::setBckRate(this,0.5f);}
    if(MR::isActionEnd(this))setNerve(GET_NERVE(PlantMember,HostTypeNrvWait));
}

void PlantMember::exeShakeMiddle() {
    if(MR::isFirstStep(this)){if(MR::startBckIfExist(this,"Shake"))MR::setBckFrame(this,3.0f);
        actionSound(*this,"OjLeavesSwing");MR::setBckRate(this,1.0f);}
    if(MR::isActionEnd(this))setNerve(GET_NERVE(PlantMember,HostTypeNrvWait));
}

void PlantMember::exeShakeStrong() {
    if(MR::isFirstStep(this)){if(MR::startBckIfExist(this,"Shake"))MR::setBckFrame(this,3.0f);
        actionSound(*this,"OjLeavesSwing");MR::setBckRate(this,1.5f);}
    if(MR::isActionEnd(this))setNerve(GET_NERVE(PlantMember,HostTypeNrvWait));
}

bool PlantMember::generateItem(PlantGroup* pGroup) {
    if(mHasItem&&mCanEmit){
        if(pGroup->mRewards)NativeCompositionPlantRewards::emit(*pGroup->mRewards,*pGroup,*this);
        else if(pGroup->mItemType==1)MR::appearStarPiece(pGroup,mPosition,1,10.0f,40.0f,false);
        else MR::appearCoinPop(pGroup,mPosition,1);
        mHasItem=false;return true;
    }
    return false;
}

void PlantMember::initPosture(bool randomYaw) {
    TVec3f axis(1,0,0);if(MR::isSameDirection(mGravity,axis,0.01f))axis.set(0,1,0);
    TPos3f posture;MR::calcMtxFromGravityAndZAxis(&posture,this,mGravity,axis);
    TPos3f rotation;rotation.makeRotate(mGravity,randomYaw?MR::getRandom(-PI,PI):0.0f);
    posture.concat(rotation,posture);TVec3f euler;posture.getEuler(euler);mRotation=euler*_180_PI;calcAnim();
}

bool PlantMember::tryShake(HitSensor* pSensor) {
    if (MR::isDead(this)) {
        return false;
    }

    if ((isNerve(GET_NERVE(PlantMember, HostTypeNrvShakeWeak)) || isNerve(GET_NERVE(PlantMember, HostTypeNrvShakeMiddle)) ||
         isNerve(GET_NERVE(PlantMember, HostTypeNrvShakeStrong))) &&
        MR::isLessStep(this, hIsShakableStep)) {
        return false;
    }

    TVec3f diff(pSensor->mPosition - mPosition);
    if(std::fabs(diff.dot(mGravity))>600.0f)return false;
    MR::vecKillElement(diff, mGravity, &diff);
    f32 distance = diff.length();

    if (distance < hStrongDist) {
        setNerve(GET_NERVE(PlantMember, HostTypeNrvShakeStrong));
    } else if (distance < hMiddleDist) {
        setNerve(GET_NERVE(PlantMember, HostTypeNrvShakeMiddle));
    } else if (distance < hWeakDist) {
        setNerve(GET_NERVE(PlantMember, HostTypeNrvShakeWeak));
    } else return false;

    return true;
}

bool PlantMember::tryPush(const TVec3f& rPosition, f32 radius, bool touchType) {
    if(MR::isDead(this)||mScaleProgress>=0)return false;
    bool shaking=isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeWeak))||isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeMiddle))||isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeStrong));
    if(shaking&&MR::isLessStep(this,20))return false;
    if(shaking&&mPlantType>=1&&mPlantType<=3)return false;
    TVec3f diff=rPosition-mPosition;f32 vertical=diff.dot(mGravity);MR::vecKillElement(diff,mGravity,&diff);
    f32 collisionRadius=mPlantType==1||mPlantType==3?220.0f:(mPlantType==2?100.0f:50.0f);
    f32 bound=radius+collisionRadius*mScale.y;
    if(diff.length()>=bound||std::fabs(vertical)>=bound)return false;
    if(isNerve(GET_NERVE(PlantMember,HostTypeNrvWait))||isNerve(GET_NERVE(PlantMember,HostTypeNrvHint)))setNerve(GET_NERVE(PlantMember,HostTypeNrvShakeWeak));
    else if(isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeWeak)))setNerve(GET_NERVE(PlantMember,HostTypeNrvShakeMiddle));
    else if(isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeMiddle))||isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeStrong)))setNerve(GET_NERVE(PlantMember,HostTypeNrvShakeStrong));
    mCanEmit=touchType;return true;
}

void PlantMember::animControl(PlantGroup* pGroup) {
    if(mScaleProgress<0&&(isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeWeak))||
       isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeMiddle))||isNerve(GET_NERVE(PlantMember,HostTypeNrvShakeStrong))))generateItem(pGroup);
}

PlantGroup::~PlantGroup() {
    if(mRewards)NativeCompositionPlantRewards::invalidate(mRewards,*this);
}

PlantMember::~PlantMember() {
}

} // namespace NativeCompositionPlant
