#include <cstdlib>
#include <cstdio>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/common-normal-spin-driver-v1/cpu-v2-owner/src/SuperSpinDriver.cpp"
#include "NativeSourceSupportPlay.hpp"
#include "NativeSuperSpinDriverState.hpp"
#include "NativeStageSpinBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Util/TalkUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/BaseMatrixFollowTargetHolder.hpp"
#include <revolution/os.h>
#include <cstring>
#include "Game/MapObj/SuperSpinDriver.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/MapObj/SpinDriverCamera.hpp"
#include "Game/MapObj/SpinDriverOperateRing.hpp"
#include "Game/MapObj/SpinDriverPathDrawer.hpp"
#include "Game/MapObj/SpinDriverShootPath.hpp"
#include "Game/MapObj/SpinDriverUtil.hpp"
#include "Game/Util.hpp"
#include "Game/Util/NativeActorObserve.hpp"

static SuperSpinDriver* diagBoundDriver=nullptr;
void diagObserveBoundDriver(){if(diagBoundDriver)OSReport("[diag-spin-owner] step=%d dead=%d clipped=%d bind=%p\n",diagBoundDriver->getNerveStep(),MR::isDead(diagBoundDriver),MR::isClipped(diagBoundDriver),diagBoundDriver->mBindActor); }
static bool diagSwing(){static const bool on=std::getenv("PETARI_DIAG_LANCEUR")!=nullptr;return on||MR::isPadSwing(WPAD_CHAN0);}
void SuperSpinDriver_FORCE_MATCH_SDATA2() {
    (void)1.0f;
    (void)MR::epsilon();
    (void)0.0f;
    (void)0.5f;
    (void)2.0f;
    (void)-1.0f;
    (void)MR::pi();
}

namespace {
    static const f32 sCanBindTime = 90;
    static s32 cSpaceFlyStartFrame = 10;
    static s32 cSpaceFlyLoopFrame = 100;
    static s32 cSpaceFlyEndFrame = 50;
};  // namespace

namespace NrvSuperSpinDriver {
    NEW_NERVE(SuperSpinDriverNrvTryDemo, SuperSpinDriver, TryDemo);
    NEW_NERVE(SuperSpinDriverNrvEmptyNonActive, SuperSpinDriver, EmptyNonActive);
    NEW_NERVE(SuperSpinDriverNrvEmptyAppear, SuperSpinDriver, EmptyAppear);
    NEW_NERVE(SuperSpinDriverNrvEmptyWait, SuperSpinDriver, EmptyWait);
    NEW_NERVE(SuperSpinDriverNrvNonActive, SuperSpinDriver, NonActive);
    NEW_NERVE(SuperSpinDriverNrvAppear, SuperSpinDriver, Appear);
    NEW_NERVE(SuperSpinDriverNrvWait, SuperSpinDriver, Wait);
    NEW_NERVE(SuperSpinDriverNrvCapture, SuperSpinDriver, Capture);
    NEW_NERVE(SuperSpinDriverNrvShootStart, SuperSpinDriver, ShootStart);
    NEW_NERVE_ONEND(SuperSpinDriverNrvShoot, SuperSpinDriver, Shoot, Shoot);
    NEW_NERVE(SuperSpinDriverNrvCoolDown, SuperSpinDriver, CoolDown);
};  // namespace NrvSuperSpinDriver

// Fix JGeometry inlining
void SuperSpinDriver_DUMMY() {
    TQuat4f e;
    e = e;
}

SuperSpinDriver::SuperSpinDriver(const char* pName, s32 color)
    : LiveActor(pName), mBindActor(), mShootPath(), mSpinDriverCamera(), mOperateRing(), mPathDrawer(), mEmptyModel(), _A4(0, 0, 0, 1),
      _B4(0, 0, 0, 1), _C4(0, 0, 0), _D0(0, 0, 0), mShootPathDirection(0, 1, 0), _E8(0, 0, 1), _F4(1, 0, 0), _100(0, 1, 0),
      mShootPathPosition(0, 0, 0), _118(0, 0, 0), _124(0, 0, 0), _134(), _138(), _13C(), mFrontAngle(), _144(), _148(), mShadowLength(-1.0f),
      mFlightTime(300), _154(50), _158(230), _15C(280), mDrawPathRangeIdx(-1), mPlayerLandRotation(), _168(), mAlreadyDoneFlagIdx(-1), mColor(color),
      _174(true), _178(), _17C(), _17D(), mIsPullPlayer(true), mIsDisableJingle() {
}

void SuperSpinDriver::init(const JMapInfoIter& rIter) {
    if (NativeOriginalStageComposition::requested()) {
        nativeSpinRequire(!mNativeG2,"duplicate init");
        mNativeG2=new NativeSuperSpinDriverState(*this,rIter);
        MR::initDefaultPos(this,rIter);
        initModelManagerWithAnm("SuperSpinDriver",nullptr,false);
        MR::connectToSceneNoSilhouettedMapObjStrongLight(this);
        MR::initShadowFromCSV(this,"Shadow");
        initParamFromJMapInfo(rIter);initGravityAxis();initSensor();
        initEffectKeeper(0,nullptr,false);initSound(6,false);
        initEventCamera(rIter);initNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvWait));
        initShootPath(rIter);initShootPathDraw(rIter);
        s32 message=-1;nativeSpinRequire(rIter.getValue<s32>("MessageId",&message),"missing MessageId");
        if(message>=0){
            mNativeG2->talk=MR::createTalkCtrl(this,rIter,"SuperSpinDriver",TVec3f(0,150,0),nullptr);
            MR::onRootNodeAutomatic(mNativeG2->talk);
            nativeSpinRequire(mNativeG2->talk,"native direct TalkCtrl unavailable");
            MR::setDistanceToTalk(mNativeG2->talk,700.0f);
        }
        MR::setClippingFar200m(this);
        MR::makeMtxTR(mNativeG2->followMatrix.mMtx,this);
        mNativeG2->followValidator=new BaseMatrixFollowValidateDelegator<SuperSpinDriver>(this,&SuperSpinDriver::isNativeFollowValid);
        MR::addBaseMatrixFollowTarget(this,rIter,&mNativeG2->followMatrix,mNativeG2->followValidator);
        initColor();initEmptyModel();
        if(MR::useStageSwitchReadA(this,rIter)){
            MR::listenStageSwitchOnA(this,MR::Functor(this,&SuperSpinDriver::requestActive));
            setNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvNonActive));
        }
        if(MR::useStageSwitchReadB(this,rIter))
            MR::listenStageSwitchOnOffB(this,MR::Functor(this,&SuperSpinDriver::requestShow),MR::Functor(this,&SuperSpinDriver::requestHide));
        // The G2 Awake wrapper returns before effects for the admitted actual -1. It is not positive Sleep.
        MR::useStageSwitchSleep(this,rIter);
        initAppearState(rIter);
        if(std::getenv("PETARI_DIAG_PLACEMENT")){s32 id=-1,sw=-1;rIter.getValue<s32>("l_id",&id);rIter.getValue<s32>("SW_APPEAR",&sw);std::fprintf(stderr,"[diag-lanceur] init id=%d SW_APPEAR=%d mort=%d\n",id,sw,int(MR::isDead(this)));}
        OSReport("[native-stage-spin-driver-init] actor=%p talk=%p message=%d path=%p drawer=%p camera=%p follow=%p model=%p realNativeInit=1\n",
                 this,mNativeG2->talk,message,mShootPath,mPathDrawer,mSpinDriverCamera,&mNativeG2->followMatrix,mModelManager);
        return;
    }

    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("SuperSpinDriver", nullptr, false);
    MR::connectToSceneNoSilhouettedMapObjStrongLight(this);

    initParamFromJMapInfo(rIter);
    initGravityAxis();
    initSensor();
    initEffectKeeper(0, nullptr, false);
    initSound(6, false);
    initEventCamera(rIter);
    initNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait));

    MR::initShadowVolumeFlatModel(this, "SuperSpinDriverShadow", MR::getJointMtx(this, "Outside"));
    initOperateRing();
    initShootPath(rIter);
    initShootPathDraw(rIter);
    MR::setClippingFar200m(this);
    initColor();
    initEmptyModel();

    if (MR::useStageSwitchReadA(this, rIter)) {
        MR::listenStageSwitchOnA(this, MR::Functor(this, &SuperSpinDriver::requestActive));

        if (isRightToUse()) {
            setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvNonActive));
        } else {
            setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyNonActive));
        }
    }

    if (MR::useStageSwitchReadB(this, rIter)) {
        MR::listenStageSwitchOnOffB(this, MR::Functor(this, &SuperSpinDriver::requestShow), MR::Functor(this, &SuperSpinDriver::requestHide));
    }

    MR::useStageSwitchSleep(this, rIter);
    initAppearState(rIter);
}

void SuperSpinDriver::initAfterPlacement() {
    SpinDriverUtil::setShadowAndClipping(this, &_124, mShadowLength, 300.0f, &_130);

    if (mEmptyModel != nullptr) {
        SpinDriverUtil::setShadowAndClipping(mEmptyModel, &_124, mShadowLength, 300.0f, &_130);
    }
}

void SuperSpinDriver::initParamFromJMapInfo(const JMapInfoIter& rIter) {
    MR::getJMapInfoArg0NoInit(rIter, &mFlightTime);

    mShadowLength = -1.0f;
    MR::getJMapInfoArg1NoInit(rIter, &mShadowLength);

    s32 isPullPlayer = 0;

    if (MR::getJMapInfoArg2NoInit(rIter, &isPullPlayer)) {
        mIsPullPlayer = isPullPlayer != 0;
    }

    s32 isDisableJingle = 0;

    if (MR::getJMapInfoArg4NoInit(rIter, &isDisableJingle)) {
        mIsDisableJingle = isDisableJingle == 1;
    }
}

void SuperSpinDriver::initGravityAxis() {
    MR::offCalcGravity(this);

    TVec3f gravity;
    MR::calcGravityVectorOrZero(this, &gravity, nullptr, 0);

    if (MR::isNearZero(gravity)) {
        gravity.set< f32 >(0.0f, -1.0f, 0.0f);
    }

    mGravity.set(gravity);
}

void SuperSpinDriver::initSensor() {
    if(mNativeG2){
        initHitSensor(2);MR::addHitSensor(this,"bind",ATYPE_SPIN_CANNON_BIND,16,300.0f,TVec3f(0,0,0));
        MR::addHitSensorPosRide(this,"Body",16,300.0f,&_C4,TVec3f(0,0,0));MR::invalidateHitSensor(this,"Body");return;
    }

    initHitSensor(2);
    MR::addHitSensor(this, "bind", ATYPE_SPIN_CANNON_BIND, 16, 300.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorPosRide(this, "body", 16, 300.0f, &_C4, TVec3f(0.0f, 0.0f, 0.0f));
    MR::invalidateHitSensor(this, "body");
}

void SuperSpinDriver::initEmptyModel() {
    if (!isNeedEmptyModel()) {
        return;
    }

    mEmptyModel = MR::createModelObjMapObjStrongLight("\226\263\214\370\203\202\203f\203\213", "SuperSpinDriverEmpty", getBaseMtx());
    MR::startBtp(mEmptyModel, "SuperSpinDriverEmpty");
    MR::setBtpFrameAndStop(mEmptyModel, mColor);
    MR::initShadowVolumeFlatModel(mEmptyModel, "SuperSpinDriverShadow", MR::getJointMtx(this, "Outside"));
    mEmptyModel->mGravity.set(mGravity);

    if (isRightToUse()) {
        onUse();
    } else {
        offUse();
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyWait));
    }
}

void SuperSpinDriver::initEventCamera(const JMapInfoIter& rIter) {
    mSpinDriverCamera = new SpinDriverCamera();
    mSpinDriverCamera->init(rIter, this);
}

void SuperSpinDriver::initShootPath(const JMapInfoIter& rIter) {
    mPlayerLandRotation = 0.0f;
    MR::getJMapInfoArg5NoInit(rIter, &mPlayerLandRotation);

    mShootPath = new SpinDriverShootPath();
    mShootPath->initUsingParabolic(rIter, mPosition);
    mShootPath->calcInitPose(&_100, &_E8, &_F4, mPlayerLandRotation);
}

void SuperSpinDriver::initShootPathDraw(const JMapInfoIter& rIter) {
    if(std::getenv("PETARI_DIAG_PLACEMENT")){TVec3f a,b;mShootPath->calcPosition(&a,0.5f);mShootPath->calcPosition(&b,1.0f);s32 id=-1;rIter.getValue<s32>("l_id",&id);
        std::fprintf(stderr,"[diag-route] id=%d depart=%.0f,%.0f,%.0f milieu=%.0f,%.0f,%.0f arrivee=%.0f,%.0f,%.0f long=%.0f parabole=%d\n",id,mPosition.x,mPosition.y,mPosition.z,a.x,a.y,a.z,b.x,b.y,b.z,mShootPath->getTotalLength(),int(mShootPath->mUsesParabolic));}
    if(mNativeG2){
        // Actual G2 registerStorage... body is return0; it does not allocate or read a G1 progress slot.
        mDrawPathRangeIdx=0;mPathDrawer=new SpinDriverPathDrawer(mShootPath);mPathDrawer->setCoord(1.0f);mPathDrawer->initWithoutIter();return;
    }

    s32 drawPathRangeIdx = -1;
    f32 coord = 0.0f;

    MR::getJMapInfoArg7NoInit(rIter, &drawPathRangeIdx);
    mDrawPathRangeIdx = MR::registerStorageSpinDriverPathDrawRange(this, rIter, drawPathRangeIdx, &coord);

    mPathDrawer = new SpinDriverPathDrawer(mShootPath);
    mPathDrawer->setCoord(coord);
    mPathDrawer->initWithoutIter();
}

void SuperSpinDriver::initColor() {
    MR::startBtp(this, "SuperSpinDriver");
    MR::setBtpFrameAndStop(this, mColor);

    switch (mColor) {
    case 0:
        MR::startBrk(this, "Yellow");
        mPathDrawer->setColorNormal();
        break;
    case 1:
        MR::startBrk(this, "Green");
        mPathDrawer->setColorGreen();
        break;
    case 2:
        MR::startBrk(this, "Pink");
        mPathDrawer->setColorPink();
        break;
    }
}

void SuperSpinDriver::initOperateRing() {
    mOperateRing = new SpinDriverOperateRing("\221\200\215\354\203\212\203\223\203O");
    mOperateRing->initWithoutIter();
}

void SuperSpinDriver::initAppearState(const JMapInfoIter& rIter) {
    if(mNativeG2){
        // Whole source useStageSwitchSyncAppear: valid/read -> sync+virtual dead, else virtual appeared.
        bool isAppear=true;
        if(MR::isValidSwitchAppear(this)||MR::useStageSwitchReadAppear(this,rIter)){
            MR::syncStageSwitchAppear(this);makeActorDead();mSpinDriverCamera->initAppearCamera(rIter,this);isAppear=false;
        }else makeActorAppeared();
        if(MR::tryRegisterDemoCast(this,rIter)&&MR::isRegisteredDemoActionAppear(this))isAppear=false;
        if(MR::joinToGroupArray(this,rIter,"\230f\220\257\217o\214\273",32)){mSpinDriverCamera->initAppearCamera(rIter,this);isAppear=false;}
        if(isAppear){makeActorAppeared();return;}
        // Exact source arg6=-1 selects no persistence; no G1 setupAlreadyDone is called with source index0.
        s32 respawn=0;MR::getJMapInfoArg6NoInit(rIter,&respawn);nativeSpinRequire(respawn!=1,"unqualified persistence branch");
        _168=0;mAlreadyDoneFlagIdx=-1;makeActorDead();return;
    }

    bool isAppear = true;

    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::syncStageSwitchAppear(this);
        mSpinDriverCamera->initAppearCamera(rIter, this);
        isAppear = false;
    }

    if (MR::tryRegisterDemoCast(this, rIter) && MR::isRegisteredDemoActionAppear(this)) {
        isAppear = false;
    }

    if (MR::joinToGroupArray(this, rIter, "\230f\220\257\217o\214\273", 32)) {
        mSpinDriverCamera->initAppearCamera(rIter, this);
        isAppear = false;
    }

    if (isAppear) {
        makeActorAppeared();
        return;
    }

    s32 respawnType = 0;
    MR::getJMapInfoArg6NoInit(rIter, &respawnType);

    if (respawnType == 1) {
        _168 = 0;
        mAlreadyDoneFlagIdx = MR::setupAlreadyDoneFlag("\203h\203\211\203C\203o\217o\214\273\215\317\202\335", rIter, &_168);
    } else {
        _168 = 0;
        mAlreadyDoneFlagIdx = -1;
    }

    if (_168 != 0) {
        makeActorAppeared();
    } else {
        makeActorDead();
    }
}

void SuperSpinDriver::makeActorAppeared() {
    LiveActor::makeActorAppeared();

    if (mPathDrawer != nullptr && mPathDrawer->_B0 > 0.0f) {
        startPathDraw();
    }
}

void SuperSpinDriver::appear() {
    if (MR::isValidSwitchB(this) && MR::isOnSwitchB(this)) {
        return;
    }

    if(std::getenv("PETARI_DIAG_PLACEMENT")&&MR::isDead(this))std::fprintf(stderr,"[diag-lanceur] apparition pos=%.0f,%.0f,%.0f\n",mPosition.x,mPosition.y,mPosition.z);
    if (!MR::isDead(this)) {
        return;
    }

    LiveActor::appear();

    if (isRightToUse()) {
        onUse();
        requestAppear();
    } else {
        offUse();
        requestEmptyAppear();
    }

    if (mAlreadyDoneFlagIdx >= 0) {
        MR::updateAlreadyDoneFlag(mAlreadyDoneFlagIdx, 1);
    }
}

void SuperSpinDriver::control() {
    if(mNativeG2){mNativeG2->validate();if(mNativeG2->cooldown>0)--mNativeG2->cooldown;}

#ifdef PETARI_NATIVE
    {
        s32 state = 0;
        if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait))) {
            state = 1;
        } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvCapture))) {
            state = 2;
        } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShootStart))) {
            state = 3;
        } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShoot))) {
            state = 4;
        } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvCoolDown))) {
            state = 5;
        } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvAppear))) {
            state = 6;
        }
        MR::Native::publishActor("LaunchStar", mPosition, _100, state,
                                 (isNerveEnableBind() ? PETARI_ACTOR_READY : 0u) | (mBindActor != nullptr ? PETARI_ACTOR_BOUND : 0u));
    }
#endif
    if (!_174 && isFarPlayer()) {
        _174 = true;
    }

    if (_178 > 0) {
        _178--;
    }

    _17C = _178 > 0;

    mFrontAngle += _144;
    mFrontAngle = MR::repeat(mFrontAngle, -PI, TWO_PI);
    _144 *= 0.985f;
}

void SuperSpinDriver::calcAndSetBaseMtx() {
    TPos3f mtx;
    MR::makeMtxUpFrontPos(&mtx, _100, _E8, mPosition);

    TPos3f mtxRotate;
    mtxRotate.identity();
    mtxRotate.setEulerY(mFrontAngle);

    mtx.concat(mtx, mtxRotate);
    MR::setBaseTRMtx(this, mtx);
}

void SuperSpinDriver::startClipped() {
    LiveActor::startClipped();
    MR::deleteEffectAll(this);
}

void SuperSpinDriver::endClipped() {
    LiveActor::endClipped();
    endPathDraw();
}

void SuperSpinDriver::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (mBindActor != nullptr && !MR::isSensorAutoRush(pSender) && MR::tryGetItem(pSender, pReceiver)) {
        return;
    }
}

bool SuperSpinDriver::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2&&(msg==ACTMES_IS_RUSH_TAKEOVER||msg==ACTMES_AUTORUSH_BEGIN)){
        nativeSpinRequire(pSender&&pReceiver,"native bind message sensors missing");
        mNativeG2->requireNormalPlayer(pSender->mHost);
    }

    if (msg == ACTMES_IS_RUSH_TAKEOVER) {
        _178 = 60;
        return canBind(pSender, pReceiver);
    }

    if (msg == ACTMES_AUTORUSH_BEGIN) {
        _178 = 60;

        if (tryBind(pSender, pReceiver)) {
            return true;
        }
    }

    if (msg == ACTMES_RUSH_CANCEL) {
        if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShootStart)) ||
            isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShoot)) && MR::isLessStep(this, 40)) {
            return false;
        }

        if (mBindActor != nullptr) {
            mBindActor = nullptr;
            mSpinDriverCamera->cancel();
            return true;
        }
    }

    if (msg == ACTMES_RUSH_FORCE_CANCEL && mBindActor != nullptr) {
        mBindActor = nullptr;
        mSpinDriverCamera->cancel();
        return true;
    }

    if (msg == ACTMES_UPDATE_BASEMTX && mBindActor != nullptr) {
        updateBindActorMatrix();
        return true;
    }

    return false;
}

bool SuperSpinDriver::canBind(HitSensor* pSender, HitSensor* pReceiver) const {
    if(mNativeG2){nativeSpinRequire(pSender&&pReceiver,"null native bind sensors");mNativeG2->requireNormalPlayer(pSender->mHost);}

    if (!isNerveEnableBind()) {
        return false;
    }

    if (isSwingOr2PTrigger()) {
        return true;
    }

    if (mIsPullPlayer && _174 && MR::isNear(pSender, pReceiver, 240.0f)) {
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryBind(HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2){nativeSpinRequire(pSender&&pReceiver,"null native bind sensors");mNativeG2->requireNormalPlayer(pSender->mHost);}

    if (!isNerveEnableBind()) {
        return false;
    }

    if (isSwingOr2PTrigger()) {
        mBindActor = pSender->mHost;
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShootStart));
    } else if (mIsPullPlayer && _174 && MR::isNear(pSender, pReceiver, 240.0f)) {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvCapture));
    } else {
        return false;
    }

    mBindActor = pSender->mHost;
    _C4 = mBindActor->mPosition;
    _D0 = *MR::getPlayerLastMove();

    f32 length = _D0.length();

    if (length > 40.0f) {
        _D0 *= 40.0f / length;
    }

    _134 = 0.0f;
    _138 = 0.0f;
    _148 = 0.0f;
    TPos3f bindActorBaseMtx(mBindActor->getBaseMtx());
    bindActorBaseMtx.getQuat(_A4);
    _B4 = _A4;

    ::cSpaceFlyStartFrame = MR::getBckFrameMax(mBindActor, "SpaceFlyStart");
    ::cSpaceFlyLoopFrame = MR::getBckFrameMax(mBindActor, "SpaceFlyLoop");
    ::cSpaceFlyEndFrame = MR::getBckFrameMax(mBindActor, "SpaceFlyEnd");

    MR::invalidateClipping(this);

    mSpinDriverCamera->start(_100, _E8, mPosition);
    return true;
}

bool SuperSpinDriver::tryEndCapture() {
    if (MR::isGreaterStep(this, 60) && _C4.distance(mPosition) < 15.0f) {
        cancelBind();
        _174 = false;
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait));
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryForceCancel() {
    if (mBindActor == nullptr) {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvCoolDown));
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryShootStart() {
    if(mNativeG2)mNativeG2->requireNormalPlayer(mBindActor);

    bool isSwingOrPointed = diagSwing() || MR::isPlayerPointedBy2POnTriggerButton();

    if (isSwingOrPointed) {
        MR::deleteEffect(this, "SuperSpinDriverLight");
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShootStart));
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryShoot() {
    if (MR::isGreaterStep(this, 45)) {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvShoot));
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryEndShoot() {
    if (MR::isGreaterEqualStep(this, mFlightTime)) {
        endBind();
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvCoolDown));
        return true;
    }

    return false;
}

bool SuperSpinDriver::tryEndCoolDown() {
    if (MR::isGreaterStep(this, 60) && _178 == 0) {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait));
        return true;
    }

    return false;
}

bool SuperSpinDriver::trySwitchOff() {
    if (MR::isValidSwitchAppear(this) && !MR::isOnSwitchAppear(this)) {
        kill();
        return true;
    }

    return false;
}

void SuperSpinDriver::requestAppear() {
    MR::invalidateClipping(this);

    if (mSpinDriverCamera->isUseAppearCamera(this)) {
        MR::requestStartDemo(this, "\217o\214\273", GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvAppear),
                             GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvTryDemo));
    } else {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvAppear));
    }
}

void SuperSpinDriver::requestEmptyAppear() {
    MR::invalidateClipping(this);

    if (mSpinDriverCamera->isUseAppearCamera(this)) {
        MR::requestStartDemo(this, "\217o\214\273", GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyAppear),
                             GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvTryDemo));
    } else {
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyAppear));
    }
}

void SuperSpinDriver::requestActive() {
    if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvNonActive))) {
        requestAppear();
    } else if (isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyNonActive))) {
        requestEmptyAppear();
    }
}

void SuperSpinDriver::requestHide() {
    if (!MR::isDead(this)) {
        if (mBindActor != nullptr) {
            endBind();
        }

        makeActorDead();
    }
}

void SuperSpinDriver::requestShow() {
    if (MR::isDead(this)) {
        makeActorAppeared();
    }
}

void SuperSpinDriver::exeTryDemo() {
}

void SuperSpinDriver::exeEmptyNonActive() {
    if (MR::isFirstStep(this)) {
        MR::validateClipping(this);
    }

    if (isRightToUse()) {
        onUse();
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvNonActive));
    }
}

void SuperSpinDriver::exeEmptyAppear() {
    if (MR::isFirstStep(this)) {
        mSpinDriverCamera->startAppearCamera(this, _100, _E8, mPosition);

        if (!mIsDisableJingle) {
            MR::startSystemSE("SE_SY_SPIN_DRIVER_APPEAR");
            MR::startSound(this, "SE_OJ_S_SPIN_DRV_APPEAR");
        }
    }

    if (MR::isBckStopped(this)) {
        s32 frames = mSpinDriverCamera->getAppearCameraFrames();

        if (MR::isGreaterStep(this, frames)) {
            setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvEmptyWait));

            if (mSpinDriverCamera->isUseAppearCamera(this)) {
                mSpinDriverCamera->endAppearCamera(this);
                MR::endDemoWaitCameraInterpolating(this, "\217o\214\273");
            }
        }
    }
}

void SuperSpinDriver::exeEmptyWait() {
    if (MR::isFirstStep(this)) {
        MR::validateClipping(this);
    }

    if (isRightToUse()) {
        onUse();
        setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait));
    }
}

void SuperSpinDriver::exeNonActive() {
    if (MR::isFirstStep(this)) {
        MR::startBck(this, "NonActive");
        MR::validateClipping(this);
    }

    if(mNativeG2&&mNativeG2->talk)MR::tryTalkNearPlayer(mNativeG2->talk);
    addSwingSignRotateY();
}

void SuperSpinDriver::exeAppear() {
    if(mNativeG2){
        if(MR::isFirstStep(this)){
            mNativeG2->validate();mSpinDriverCamera->startAppearCamera(this,_100,_E8,mPosition);
            if(!mIsDisableJingle){mNativeG2->sound(*this,"SuperSpinDriver","SySpinDriverAppear");mNativeG2->sound(*this,"SuperSpinDriver","OjSSpinDrvAppear");}
            MR::startAction(this,"Appear");_144=0;mNativeG2->cooldown=45;
        }
        if(MR::isBckStopped(this)&&MR::isGreaterStep(this,mSpinDriverCamera->getAppearCameraFrames())){
            setNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvWait));
            if(mSpinDriverCamera->isUseAppearCamera(this)){mSpinDriverCamera->endAppearCamera(this);MR::endDemoWaitCameraInterpolating(this,"\217o\214\273");}
        }return;
    }

    if (MR::isFirstStep(this)) {
        mSpinDriverCamera->startAppearCamera(this, _100, _E8, mPosition);

        if (!mIsDisableJingle) {
            MR::startSystemSE("SE_SY_SPIN_DRIVER_APPEAR");
            MR::startSound(this, "SE_OJ_S_SPIN_DRV_APPEAR");
        }

        MR::startBck(this, "Appear");
        _144 = 0.0f;
    }

    if (MR::isBckStopped(this)) {
        s32 frames = mSpinDriverCamera->getAppearCameraFrames();

        if (MR::isGreaterStep(this, frames)) {
            setNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait));

            if (mSpinDriverCamera->isUseAppearCamera(this)) {
                mSpinDriverCamera->endAppearCamera(this);
                MR::endDemoWaitCameraInterpolating(this, "\217o\214\273");
            }
        }
    }
}

void SuperSpinDriver::exeWait() {
    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state=Wait actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);
    if(mNativeG2){
        mNativeG2->validate();
        if(MR::isFirstStep(this)){MR::startAction(this,"Wait");MR::validateClipping(this);}
        if(mNativeG2->cooldown<=0)addSwingSignRotateY();
        if(_178>0){mNativeG2->sound(*this,"SuperSpinDriver","OjLvSSpinDrvShine");if(!_17C){MR::emitEffect(this,"SuperSpinDriverLight");mNativeG2->csSound("CS_SPIN_BIND",nullptr);}}
        else MR::deleteEffect(this,"SuperSpinDriverLight");
        if(mNativeG2->talk)MR::tryTalkNearPlayer(mNativeG2->talk);
        trySwitchOff();return;
    }

    if (MR::isFirstStep(this)) {
        MR::startBck(this, "Wait");
        MR::validateClipping(this);
    }

    if (MR::isGreaterStep(this, ::sCanBindTime)) {
        addSwingSignRotateY();
    }

    if (_178 > 0) {
        MR::startLevelSound(this, "SE_OJ_LV_S_SPIN_DRV_SHINE");

        if (!_17C) {
            MR::emitEffect(this, "SuperSpinDriverLight");
            MR::startCSSound("CS_SPIN_BIND", nullptr, 0);
        }

    } else {
        MR::deleteEffect(this, "SuperSpinDriverLight");
    }

    if (trySwitchOff()) {
        (void)0.0f;
    }
}

void SuperSpinDriver::exeCapture() {
    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state=Capture actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);
    if (tryForceCancel()) {
        MR::deleteEffect(this, "SuperSpinDriverLight");
    } else {
        if (MR::isFirstStep(this)) {
            MR::emitEffect(this, "SuperSpinDriverLight");
            MR::startBckPlayer("SpinDriverWait", "SuperSpinDriverCapture");
            _144 = 0.0f;
        }

        if(mNativeG2){mNativeG2->sound(*this,"SuperSpinDriver","OjLvSSpinDrvShine");mNativeG2->sound(*this,"SuperSpinDriver","OjLvSpinDrvCapture");}
        else{MR::startLevelSound(this,"SE_OJ_LV_S_SPIN_DRV_SHINE");MR::startLevelSound(this,"SE_OJ_LV_SPIN_DRV_CAPTURE");}
        moveBindPosToCenter();
        f32 rate = MR::calcNerveRate(this, 60);
        _134 = rate;
        updateBindActorPoseToShoot((f64)rate);
        _144 += 0.0040f;
        MR::tryRumblePadWeak(this, WPAD_CHAN0);
        _178 = 60;

        if (!tryEndCapture()) {
            if (!tryShootStart()) {
                return;
            }
        }
    }
}

void SuperSpinDriver::endShoot() {
    if(mNativeG2){MR::invalidateHitSensor(this,"Body");return;}

    MR::invalidateHitSensor(this, "body");
    mOperateRing->reset();
}

void SuperSpinDriver::exeCoolDown() {
    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state=CoolDown actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);
    // BUG, is supposed to be a conditional to call tryEndCoolDown

    if (MR::isFirstStep(this)) {
    }

    if (!tryEndCoolDown()) {
        trySwitchOff();
    }
}

void SuperSpinDriver::exeShootStart() {
    if(std::getenv("PETARI_DIAG_SPIN_TRACE"))diagBoundDriver=this;
    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state=ShootStart actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);
    if(mNativeG2){
        if(tryForceCancel())return;mNativeG2->requireNormalPlayer(mBindActor);
        if(MR::isFirstStep(this)){
            mNativeG2->sound(*this,"Mario","SpinAttack");mNativeG2->csSound("CS_SPIN_DRIVE_LONG","SE_SY_CS_S_SPIN_DRV_START");
            mNativeG2->sound(*this,"SuperSpinDriver","OjSSpinDrvPrepJump");
            if(MR::isInAreaObj("Water",mPosition))mNativeG2->sound(*this,"SuperSpinDriver","PmSpinDrvInWater1");
            MR::deleteEffectAll(this);MR::emitEffect(this,"SuperSpinDriverStart");MR::startAction(this,"Start");
            MR::startBckPlayer("SuperSpinDriverStart","SuperSpinDriverShoot");_118=_C4;updateBindActorPoseToShoot(1.0f);
        }
        const float rate=MR::calcNerveRate(this,15);_C4=mPosition*rate+_118*(1.0f-rate);_144*=0.8f;
        MR::tryRumblePadMiddle(this,WPAD_CHAN0);tryShoot();return;
    }

    if (tryForceCancel()) {
        return;
    }

    if (MR::isFirstStep(this)) {
        MR::startSound(mBindActor, "SE_PM_SPIN_ATTACK");
        MR::startCSSound("CS_SPIN_DRIVE_LONG", "SE_SY_CS_S_SPIN_DRV_START", 0);
        MR::startSound(this, "SE_OJ_S_SPIN_DRV_PREP_JUMP");

        if (MR::isInAreaObj("Water", mPosition)) {
            MR::startSound(this, "SE_PM_SPIN_DRV_IN_WATER_1");
        }

        MR::deleteEffectAll(this);
        MR::emitEffect(this, "SuperSpinDriverStart");
        MR::startBck(this, "Start");
        MR::startBckPlayer("SuperSpinDriverStart", "SuperSpinDriverShoot");
        _118 = _C4;
        updateBindActorPoseToShoot(1.0f);
    }

    f32 rate = MR::calcNerveRate(this, 15);

    _C4 = mPosition * rate + _118 * (1.0f - rate);
    _144 *= 0.8f;

    MR::tryRumblePadMiddle(this, WPAD_CHAN0);

    if (tryShoot()) {
        return;
    }
}

void SuperSpinDriver::exeShoot() {
    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state=Shoot actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);
    if(mNativeG2){
        if(tryForceCancel())return;mNativeG2->requireNormalPlayer(mBindActor);
        if(MR::isFirstStep(this)){
            calcShootMotionTime();MR::validateHitSensor(this,"Body");MR::shakeCameraStrong();MR::tryRumblePadVeryStrong(this,WPAD_CHAN0);
            mShootPathDirection=_100;startPathDraw();
        }
        const float rate=MR::calcNerveRate(this,mFlightTime);updatePathDraw(rate);updateBindPosition(rate);
        if(!MR::isNearZero(mShootPathDirection)){TVec3f direction;MR::normalize(mShootPathDirection,&direction);turnBindHead(direction,0.4f);}
        updateShootMotion();
        if(_154<=getNerveStep()&&getNerveStep()<=_158){float v=MR::normalize(getNerveStep(),_154,_158);_138=_13C*MR::getEaseOutValue(v,0.0f,1.0f,1.0f);}
        if(std::getenv("PETARI_DIAG_SPIN_TRACE") && getNerveStep()%30==0) OSReport("[diag-spin-path] step=%d rate=%.3f pos=%.1f,%.1f,%.1f\n",getNerveStep(),rate,_C4.x,_C4.y,_C4.z);
        _148=PI*MR::normalize(getNerveStep(),_158,_15C);
        mSpinDriverCamera->update(mShootPathDirection,mShootPathPosition);tryEndShoot();return;
    }

    if (tryForceCancel()) {
        return;
    }

    if (MR::isFirstStep(this)) {
        calcShootMotionTime();
        MR::validateHitSensor(this, "body");

        if (false && MR::hasME()) {
            MR::startSystemME("ME_MAGIC_L");
        } else {
            MR::startSystemSE("SE_SY_S_SPIN_DRV_ME_ALT");
        }

        MR::startSound(this, "SE_OJ_S_SPIN_DRV_JUMP");
        MR::startSound(mBindActor, "SE_PV_JUMP_JOY");

        if (MR::isInAreaObj("Water", mPosition)) {
            MR::startSound(this, "SE_PM_SPIN_DIV_IN_WATER_2");
        }

        MR::startBckPlayer("SpaceFlyStart", "SuperSpinDriverFlyStart");
        MR::shakeCameraStrong();

        MR::tryRumblePadVeryStrong(this, WPAD_CHAN0);
        mShootPathDirection.set(_100);
        mOperateRing->reset();
        startPathDraw();
    }

    f32 rate = MR::calcNerveRate(this, mFlightTime);
    updatePathDraw(rate);
    updateOperateRate();
    updateBindPosition(rate);

    if (!MR::isNearZero(mShootPathDirection)) {
        TVec3f stack_2C;
        TVec3f stack_20 = mShootPathDirection + (mOperateRing->mDirection * mOperateRing->mRadiusRate) * 0.8f;
        MR::normalize(stack_20, &stack_2C);
        turnBindHead(stack_2C, 0.4f);
    }

    if (_154 <= getNerveStep() && getNerveStep() <= _158) {
        f32 v = MR::normalize(getNerveStep(), _154, _158);
        _138 = _13C * MR::getEaseOutValue(v, 0.0f, 1.0f, 1.0f);
    }

    _148 = PI * MR::normalize(getNerveStep(), _158, _15C);
    updateShootMotion();
    mSpinDriverCamera->update(mShootPathDirection, mShootPathPosition);

    if (tryEndShoot()) {
        return;
    }
}

void SuperSpinDriver::updateShootMotion() {
    if(mNativeG2){
        mNativeG2->requireNormalPlayer(mBindActor);nativeSpinRequire(!mNativeG2->shortMotion,"short-motion stage outside this profile");
        nativeSpinRequire(mNativeG2->supportPlay&&!mNativeG2->supportPlay->active(),"source SupportPlay owner active before launch effects");
        if(MR::isFirstStep(this)){
            MR::startBckPlayer("SpaceFlyStart","SuperSpinDriverFlyStart");
            if(false&&MR::hasME())MR::startSystemME("ME_MAGIC_L");else mNativeG2->sound(*this,"SuperSpinDriver","SySSpinDrvMeAlt");
            mNativeG2->sound(*this,"SuperSpinDriver","OjSSpinDrvJump");
            mNativeG2->sound(*this,"Mario",mFlightTime<180?"JumpObj":"StarRingStart");
            if(mNativeG2->supportPlay->active())mNativeG2->sound(*this,"Mario","SupportTicoSpinDriverShoot");
            if(MR::isInAreaObj("Water",mPosition))mNativeG2->sound(*this,"SuperSpinDriver","PmSpinDivInWater2");
        }
        if(MR::isStep(this,_154))MR::startBckPlayer("SpaceFlyLoop","SuperSpinDriverFlyLoop");
        if(MR::isLessStep(this,_158))MR::startLevelSound(mBindActor,"SE_PM_LV_S_SPIN_DRV_FLY");
        if(MR::isStep(this,_158)){
            MR::startBckPlayer("SpaceFlyEnd","SuperSpinDriverFlyEnd");mNativeG2->sound(*this,"Mario","SpinDrvCoolDown");
            if(mFlightTime>134)mNativeG2->sound(*this,"Mario","JumpSV");
        }
        if(MR::isStep(this,_15C))MR::startBckPlayer("Fall","SuperSpinDriverFall");return;
    }

    if (MR::isStep(this, _154)) {
        MR::startBckPlayer("SpaceFlyLoop", "SuperSpinDriverFlyLoop");
    }

    if (MR::isLessStep(this, _158)) {
        MR::startLevelSound(mBindActor, "SE_PM_LV_S_SPIN_DRV_FLY");
    }

    if (MR::isStep(this, _158)) {
        MR::startBckPlayer("SpaceFlyEnd", "SuperSpinDriverFlyEnd");
        MR::startSound(mBindActor, "SE_PM_S_SPIN_DRV_COOL_DOWN");
        MR::startSound(mBindActor, "SE_PV_JUMP_S");
    }

    if (MR::isStep(this, _15C)) {
        MR::startBckPlayer("Fall", "SuperSpinDriverFall");
    }
}

void SuperSpinDriver::cancelBind() {
    if (mBindActor != nullptr) {
        MR::endBindAndPlayerJump(this, _D0, 0);
        mBindActor = nullptr;
    }

    mSpinDriverCamera->cancel();
}

void SuperSpinDriver::endBind() {
    MR::endBindAndSpinDriverJump(this, _D0);
    mBindActor = nullptr;
    mSpinDriverCamera->end();
}

void SuperSpinDriver::updateBindActorMatrix() {
    if(mNativeG2){
        mNativeG2->requireNormalPlayer(mBindActor);
        TPos3f yaw;yaw.identity();yaw.setEulerY(_138);yaw.setTrans(0.0f,0.0f,0.0f);
        TPos3f pitch;pitch.identity();pitch.setEulerX(_148);
        TPos3f actual;actual.setQT(_B4,_C4);actual.concat(actual,pitch);actual.concat(actual,yaw);
        // The real Mario special case writes its native base matrix; Follow borrows this exact result.
        MR::setPlayerBaseMtx(actual.mMtx);mNativeG2->followMatrix.set(actual);return;
    }

    TPos3f mtx;
    mtx.identity();
    mtx.setEulerY(_138);
    f32 offset = -75.0f;
    const f32 rate = mOperateRing->mRadiusRate;
    offset *= rate;
    mtx.setTrans(0.0f, offset, 0.0f);

    TPos3f mtx2;
    mtx2.identity();
    mtx2.setEulerX(_148);

    TPos3f mtx3;
    mtx3.setQT(_B4, _C4);

    mtx3.concat(mtx3, mtx2);
    mtx3.concat(mtx3, mtx);
    MR::setBaseTRMtx(mBindActor, mtx3);
}

void SuperSpinDriver::updateBindActorPoseToShoot(f32 a1) {
    TPos3f stack_18;
    stack_18.identity();

    MR::makeMtxUpFront(&stack_18, _100, _E8);

    TQuat4f stack_8;
    stack_18.getQuat(stack_8);

    _B4.set(_A4);
    _B4.slerp(stack_8, a1);
}

void SuperSpinDriver::turnBindHead(const TVec3f& rVec, f32 a2) {
    TVec3f quatYDir;
    _B4.getYDir(quatYDir);

    TQuat4f quat;
    quat.setRotate(quatYDir, rVec, a2);

    _B4.mult(quat);
    _B4.normalize();
}

void SuperSpinDriver::moveBindPosToCenter() {
    TVec3f pos(mPosition);
    _C4 += _D0;

    TVec3f vec(pos - _C4);
    f32 scalar;
    MR::separateScalarAndDirection(&scalar, &vec, vec);

    _D0 += vec * 1.5f * (scalar / 120.0f);

    _D0.mult(0.8f);
}

void SuperSpinDriver::startPathDraw() {
    if (mPathDrawer != nullptr) {
        if (MR::isDead(mPathDrawer)) {
            mPathDrawer->appear();
            MR::emitEffect(this, "EndGlow");
        }
    }
}

void SuperSpinDriver::endPathDraw() {
    if (mPathDrawer != nullptr) {
        if (!MR::isDead(mPathDrawer)) {
            MR::emitEffect(this, "EndGlow");
        }
    }
}

void SuperSpinDriver::updatePathDraw(f32 coord) {
    if(mNativeG2){
        if(!mPathDrawer)return;mPathDrawer->setCoord(coord);
        // G2 update reads real stage/scenario then reaches literal BLR; never dispatch index0 into G1 storage.
        return;
    }

    if (mPathDrawer == nullptr) {
        return;
    }

    mPathDrawer->setCoord(coord);

    if (mDrawPathRangeIdx >= 0) {
        MR::updateStorageSpinDriverPathDrawRange(mDrawPathRangeIdx, mPathDrawer->_B0);
    }
}

void SuperSpinDriver::updateOperateRate() {
    f32 rate = 0.0f;

    if (_17D && _154 > 0 && _158 > 0 && _15C > 0) {
        if (MR::isLessStep(this, _154)) {
            rate = 0.0f;
        } else if (MR::isLessStep(this, _158)) {
            s32 min = _154;
            rate = MR::normalize(getNerveStep(), _154, _154 + MR::min(5, _15C - _158));
        } else if (MR::isLessStep(this, _15C)) {
            rate = 1.0f - MR::normalize(getNerveStep(), _158, _15C);
        }
    }

    mOperateRing->setRadiusRate(rate);
}

void SuperSpinDriver::updateBindPosition(f32 coord) {
    if(mNativeG2){
        mShootPath->calcPosition(&mShootPathPosition,coord);TVec3f direction;mShootPath->calcDirection(&direction,coord,0.01f);
        if(!MR::isNearZero(direction))mShootPathDirection=direction;
        TVec3f previous=_C4;_C4=mShootPathPosition;_D0=_C4-previous;return;
    }

    mShootPath->calcPosition(&mShootPathPosition, coord);

    TVec3f direction;
    mShootPath->calcDirection(&direction, coord, 0.0099999998f);

    if (!MR::isNearZero(direction)) {
        mShootPathDirection = direction;
    }

    mOperateRing->update(mShootPathPosition, mShootPathDirection);
    TVec3f stack_20 = _C4;
    TVec3f stack_14 = mShootPathPosition + mOperateRing->_A4;
    _C4.set(stack_14);
    _D0 = _C4 - stack_20;
}

void SuperSpinDriver::calcShootMotionTime() {
    if (mFlightTime < 20) {
        _154 = -1;
        _158 = -1;
        _15C = 0;
        return;
    }

    if (mFlightTime < 20 + ::cSpaceFlyEndFrame) {
        _154 = -1;
        _158 = 0;
        _15C = mFlightTime - 20;
        return;
    }

    _158 = mFlightTime - (20 + ::cSpaceFlyEndFrame);
    _15C = mFlightTime - 20;

    s32 temp = 0.2f * mFlightTime;

    if (temp > 90) {
        temp = 90;
    }

    _154 = (temp / ::cSpaceFlyStartFrame) * ::cSpaceFlyStartFrame;

    if (_158 <= _154) {
        _154 = 0;
    }

    s32 temp2 = ((_158 - _154) * 0.05f) / TWO_PI;
    _138 = 0.0f;
    _13C = TWO_PI * temp2;
}

void SuperSpinDriver::addSwingSignRotateY() {
    if (isSwingOr2PTrigger()) {
        _144 += 0.1f;

        if (_144 > 0.23f) {
            _144 = 0.23f;
        }
    }
}

void SuperSpinDriver::onUse() {
    if (mEmptyModel != nullptr) {
        mEmptyModel->kill();
    }

    MR::showModel(this);
}

void SuperSpinDriver::offUse() {
    if (mEmptyModel != nullptr) {
        mEmptyModel->appear();
    }

    MR::hideModelAndOnCalcAnim(this);
}

bool SuperSpinDriver::isNeedEmptyModel() const {
    switch (mColor) {
    case 1:
        return true;
    default:
        return false;
    }
}

bool SuperSpinDriver::isRightToUse() const {
    switch (mColor) {
    case 1:
        return MR::isOnGameEventFlagGreenDriver();
    default:
        return true;
    }
}

bool SuperSpinDriver::isNerveEnableBind() const {
    if(mNativeG2)return isNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvWait))&&mNativeG2->cooldown==0;

    return isNerve(GET_NERVE(SuperSpinDriver, SuperSpinDriverNrvWait)) && MR::isGreaterStep(this, ::sCanBindTime);
}

bool SuperSpinDriver::isSwingOr2PTrigger() const {
    if(mNativeG2){
        mNativeG2->validate();nativeSpinRequire(!MR::isConnectedWPad(WPAD_CHAN1),"2P trigger outside exact profile");
        return diagSwing();
    }

    return MR::isPadSwing(WPAD_CHAN0) || MR::isPlayerPointedBy2POnTriggerButton();
}

bool SuperSpinDriver::isFarPlayer() const {
    return !MR::isNearPlayerAnyTime(this, 350.0f);
}

namespace MR {
    NameObj* createSuperSpinDriverYellow(const char* pName) {
        return new SuperSpinDriver(pName, 0);
    }

    NameObj* createSuperSpinDriverGreen(const char* pName) {
        return new SuperSpinDriver(pName, 1);
    }

    NameObj* createSuperSpinDriverPink(const char* pName) {
        return new SuperSpinDriver(pName, 2);
    }
};  // namespace MR

SuperSpinDriver::~SuperSpinDriver() {
#ifdef PETARI_NATIVE
    delete mNativeG2;mNativeG2=nullptr;
#endif
}
void SuperSpinDriver::makeActorDead() {
    LiveActor::makeActorDead();
#ifdef PETARI_NATIVE
    if(mNativeG2&&mPathDrawer)mPathDrawer->makeActorDead();
#endif
}
bool SuperSpinDriver::isNativeFollowValid(s32) const {
    return isNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvShootStart))||isNerve(GET_NERVE(SuperSpinDriver,SuperSpinDriverNrvShoot));
}
