#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/MapObj/PowerStar.cpp"
#include "Game/MapObj/PowerStar.hpp"
#include "Game/Camera/CameraTargetArg.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/MapObj/PowerStarAppearPoint.hpp"
#include "Game/MapObj/PowerStarHolder.hpp"
#include "Game/NameObj/NameObjArchiveListCollector.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/GravityUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LightUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/ModelUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SequenceUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/NativeActorObserve.hpp"
#ifdef PETARI_NATIVE
#include <petari/milestone.hpp>
#include <petari/progress_hook.hpp>
#endif
#include "Game/Util/StarPointerUtil.hpp"


// Num駻os G2 du DOL : le moteur Mac garde les 駭um駻ations de G1.
#ifdef PETARI_NATIVE
#define POWER_STAR_SENSOR_TYPE ATYPE_POWER_STAR_BIND
#else
#define POWER_STAR_SENSOR_TYPE 0x61
#endif
namespace MR {
    void startActionSound(const LiveActor*, const char*, s32, s32, s32);
    bool isStagePlayStarChance(s32);
    void startStarChanceBGM2(bool);
    bool isSupportPlayActive();
    bool isPlayerElementModeYoshi();
    bool isPowerStarGetDemoActive();
    bool isStageScoreAttack();
    void registerDemoSimpleCastAll(LiveActor*);
    void endGalaxyCometEvent();
    ModelObj* createDemoObj(const char*, const char*, MtxPtr);
    ModelObj* createDemoObj(const char*, const char*, const char*, MtxPtr);
    ModelObj* createDemoObjWithAnimArc(const char*, const char*, const char*, MtxPtr);
    ModelObj* createDemoObjWithAnimArc(const char*, const char*, const char*, const char*, MtxPtr);
    ModelObj* createModelObjIndirectMapObj(const char*, const char*, MtxPtr);
    bool useStageSwitchAwake(LiveActor*, const JMapInfoIter&);
    bool tryRegisterNamePosLinkObj(const NameObj*, const JMapInfoIter&, const char*);
    s32 getPlayerLife();
    void requestPointLight(const LiveActor*, TVec3f, Color8, f32, f32, s32);
    bool startAnimCameraTargetSelf(const LiveActor*, const ActorCameraInfo*, const char*, s32, bool, f32);
    bool isPowerStarBronzeInCurrentStage(s32);
    void initActor(LiveActor*, const JMapInfoIter&, const char*, bool);
    void setShadowDropDirectionPtrAll(LiveActor*, const TVec3f*);
    bool isProductGameScene();
    void setPlayerBaseMtx(MtxPtr);
}
namespace GameSequenceFunction { void setClearedPowerStarNum(s32); }
void fn_8005BBE0(bool);
void fn_80024F50();
s32 fn_802DEFF0(const NameObj*, s32, bool*);
s32 fn_802DF0C0(bool*);
void fn_802654A0();
bool fn_804D7EE0();
extern "C" int snprintf(char*, unsigned long, const char*, ...);

void PowerStar_FORCE_MATCH_SDATA2() {
    (void)1.0f;
    (void)0.0f;
    (void)0.5f;
    (void)3.0f;
    (void)MR::pi();
    (void)2.0f;
}

const GXColor lightColor[] = {
    {0x96, 0x96, 0x32, 0}, {0x32, 0x32, 0x96, 0}, {0x32, 0x96, 0x32, 0}, {0x96, 0x32, 0x32, 0}, {0x64, 0x64, 0x64, 0},
};

namespace {
    const char* const cAppearDemoName = "\203\160\203\217\201\133\203\130\203\136\201\133\217\157\214\273";
    const char* const cStageClearAnimNameKoopaVs3 = "GrandStarGetKoopaVs3";

    void setupColor(LiveActor* pActor, bool isGot, int frame) {
        MR::startBtp(pActor, "PowerStarColor");
        MR::startBrk(pActor, "PowerStarColor");
        MR::startBtk(pActor, "PowerStarColor");
        MR::setBtpFrameAndStop(pActor, frame);
        MR::setBrkFrameAndStop(pActor, frame);
        MR::setBtkFrameAndStop(pActor, frame);
        MR::startBva(pActor, "PowerStarColor");
        MR::setBvaFrameAndStop(pActor, isGot ? 1.0f : 0.0f);
    }

    void setupColorGrandStar(LiveActor* pActor, bool isGot, int frame) {
        MR::hideMaterial(pActor, "FooMat");
        MR::hideMaterial(pActor, "GrandStarBronze");
        MR::hideMaterial(pActor, "GrandStarEmpty");

        if (isGot) {
            MR::showMaterial(pActor, "GrandStarEmpty");
        } else if (frame == 1) {
            MR::showMaterial(pActor, "GrandStarBronze");
        } else {
            MR::showMaterial(pActor, "FooMat");
        }
    }

    void requestPointLight(const LiveActor* pActor, int a2) {
        TVec3f jointPos;

        MR::copyJointPos(pActor, "PowerStar", &jointPos);
        MR::requestPointLight(pActor, TVec3f(jointPos), lightColor[a2], 1.0f, -1.0f, -1);
    }

    inline f32 clampRadius(f32 value, f32 min, f32 max) {
        if (value < min) {
            return min;
        }

        return value > max ? max : value;
    }

#ifndef PETARI_NATIVE
    ModelObj* createDemoModel(const char* pName, const char* pModel, const char* pAnimName, const char* pAnimArc, MtxPtr pMtx) {
        ModelObj* pObj;

        if (pAnimArc != nullptr) {
            if (pAnimName != nullptr) {
                pObj = MR::createDemoObjWithAnimArc(pName, pModel, pAnimArc, pAnimName, pMtx);
            } else {
                pObj = MR::createDemoObjWithAnimArc(pName, pModel, pAnimArc, pMtx);
            }
        } else if (pAnimName != nullptr) {
            pObj = MR::createDemoObj(pName, pModel, pAnimName, pMtx);
        } else {
            pObj = MR::createDemoObj(pName, pModel, pMtx);
        }

        MR::invalidateClipping(pObj);
        pObj->makeActorDead();
        return pObj;
    }
#endif

    const char* getEffectNameBronze(char* pBuffer, u32 size, const char* pName, int frame, bool isGrandStar) {
        if (frame == 1 && !isGrandStar) {
            snprintf(pBuffer, size, "%sBronze", pName);
            return pBuffer;
        }

        return pName;
    }

    const char* getEffectName(char* pBuffer, u32 size, const char* pName, int frame, bool isGrandStar) {
        if (frame == 2) {
            snprintf(pBuffer, size, "%sGreen", pName);
            return pBuffer;
        }

        return getEffectNameBronze(pBuffer, size, pName, frame, isGrandStar);
    }
};  // namespace

namespace NrvPowerStar {
    NEW_NERVE(PowerStarNrvWaitStartAppear, PowerStar, WaitStartAppear);
    NEW_NERVE(PowerStarNrvAppearDemoRise, PowerStar, AppearDemoRise);
    NEW_NERVE(PowerStarNrvAppearDemoMove, PowerStar, AppearDemoMove);
    NEW_NERVE(PowerStarNrvAppearDemoBossRise, PowerStar, AppearDemoBossRise);
    NEW_NERVE(PowerStarNrvAppearDemoBossMove, PowerStar, AppearDemoBossMove);
    NEW_NERVE(PowerStarNrvWait, PowerStar, Wait);
    NEW_NERVE(PowerStarNrvStageClearDemo, PowerStar, StageClearDemo);
};  // namespace NrvPowerStar

PowerStar::PowerStar(const char* pName)
    : LiveActor(pName), mPowerStarId(-1), mIsInDemo(false), mAppearPosition(gZeroVec), mInitRotation(gZeroVec), mInitPosition(gZeroVec),
      mPowerStarModelObj(nullptr), mPeachModelObj(nullptr), mTicoBabyModelObj(nullptr), mSupportTicoModelObj(nullptr), mIsSkipAppearDemo(false),
      mIsAppearBoss(false), mColorFrame(0), mIsGrandStar(false), mIsGravityRise(false), mIsKeepRotate(false), mIsMapToolDemoPos(false), mCameraInfo(nullptr),
      mCameraActor(nullptr), mIsAwake(false) {
    _B8.identity();
    mBaseMtx.identity();
    _144.identity();
}

#ifdef PETARI_NATIVE
void PowerStar::init(const JMapInfoIter& rIter) {
    mIsGreenStar = MR::isEqualObjectName(rIter, "GreenStar");
    mIsGrandStar = MR::isEqualObjectName(rIter, "GrandStar");

    initMapToolInfo(rIter);
    initModel(rIter);

    if (mIsGrandStar) {
        MR::connectToSceneIndirectMapObj(this);
        initSensorGrandStar();
    } else {
        MR::connectToSceneNoSilhouettedMapObj(this);
        initHitSensor(1);
        MR::addHitSensor(this, "body", ATYPE_POWER_STAR_BIND, 8, 75.0f, TVec3f(0.0f, 0.0f, 0.0f));
    }

    initEffectKeeper(0, nullptr, false);

    if (MR::isGalaxyGhostCometAppearInCurrentStage()) {
        MR::invalidateClipping(this);
    } else {
        MR::setClippingTypeSphere(this, 5000.0f);
    }

    initShadow(rIter);
    MR::initActorCamera(this, rIter, &mCameraInfo);
    ModelObj* power_star_mdl = mPowerStarModelObj;
    ActorCameraInfo* cam_info = mCameraInfo;
    MR::initAnimCamera(power_star_mdl, cam_info, mIsGrandStar ? "GrandStarGet" : "PowerStarGet");

    if (mIsGrandStar) {
        if (MR::isStageKoopaVs()) {
            bool isStageV3 = MR::isStageKoopaVs3();
            power_star_mdl = mPowerStarModelObj;
            cam_info = mCameraInfo;
            MR::initAnimCamera(power_star_mdl, cam_info, isStageV3 ? "DemoKoopaGrandStarVs3" : "DemoKoopaGrandStar");

            if (MR::isStageKoopaVs3()) {
                MR::initAnimCamera(mPowerStarModelObj, mCameraInfo, ::cStageClearAnimNameKoopaVs3);
            }
        }
    }

    if (MR::tryRegisterDemoCast(this, rIter)) {
        MR::registerDemoSimpleCastAll(this);
    }

    initSound(4, false);
    initNerve(GET_NERVE(PowerStar, PowerStarNrvWait));

    if (mPowerStarId == -1) {
        if (mIsInDemo) {
            makeActorDead();
        } else {
            makeActorAppeared();
        }
    } else {
        makeActorAppeared();
    }
}
#else
void PowerStar::init(const JMapInfoIter& rIter) {
    mIsGrandStar = MR::isEqualObjectName(rIter, "GrandStar");
    mIsGreenStar = MR::isEqualObjectName(rIter, "GreenStar");
    initNerve(GET_NERVE(PowerStar, PowerStarNrvWait));
    initMapToolInfo(rIter);
    initModel(rIter);

    if (mIsGrandStar) {
        initSensorGrandStar();
    } else {
        initHitSensor(1);
        MR::addHitSensor(this, "Body", POWER_STAR_SENSOR_TYPE, 8, 75.0f, TVec3f(0.0f, 0.0f, 0.0f));
    }

    initShadow(rIter);
    MR::initActorCamera(this, rIter, &mCameraInfo);
    MR::initAnimCamera(mPowerStarModelObj, mCameraInfo, getStarGetAnimCameraName());
    MR::initAnimCamera(mPowerStarModelObj, mCameraInfo, mIsGrandStar ? "YoshiGrandStarGet" : "YoshiPowerStarGet");

    if (MR::isStageScoreAttack()) {
        MR::registerDemoSimpleCastAll(this);
    }

    MR::tryRegisterNamePosLinkObj(this, rIter, "スターゲットデモ座標");

    if (mPowerStarId == -1) {
        if (mIsInDemo) {
            makeActorDead();
        } else if (mIsAwake) {
            makeActorDead();
        } else {
            makeActorAppeared();
        }
    } else {
        makeActorAppeared();
    }
}
#endif

void PowerStar::initAfterPlacement() {
}

void PowerStar::appear() {
    LiveActor::appear();
    MR::invalidateClipping(this);
    requestAppearOrWait();
    fn_80024F50();
}

void PowerStar::makeActorAppeared() {
    mInitPosition.set(mPosition);
    initPosture();
    LiveActor::makeActorAppeared();
    setNerve(GET_NERVE(PowerStar, PowerStarNrvWait));
}

void PowerStar::requestAppear() {
    fn_80024F50();
    makeActorAppeared();
    MR::invalidateClipping(this);
    MR::hideModel(this);
    MR::invalidateHitSensors(this);
    setNerve(GET_NERVE(PowerStar, PowerStarNrvWaitStartAppear));
    const Nerve* pNerve = GET_NERVE(PowerStar, PowerStarNrvAppearDemoRise);

    if (mIsAppearBoss) {
        pNerve = GET_NERVE(PowerStar, PowerStarNrvAppearDemoBossRise);
    }

    MR::requestStartDemoWithoutCinemaFrame(this, ::cAppearDemoName, pNerve, nullptr);
}

void PowerStar::setDemoAppearPos(const TVec3f& rVec) {
    bool isGroupExist = MR::getGroupFromArray(this);

    if (isGroupExist) {
        mCameraActor = getNearestAppearPoint(rVec);
        mAppearPosition.set(mCameraActor->mPosition);
    }

    mPosition.set(rVec);
}

bool PowerStar::isEndAppearDemo() const {
    return isNerve(GET_NERVE(PowerStar, PowerStarNrvWait)) || isNerve(GET_NERVE(PowerStar, PowerStarNrvStageClearDemo));
}

void PowerStar::offAppearDemo() {
    mIsInDemo = false;
}

void PowerStar::setupColor(LiveActor* pActor, const NameObj* pNameObj, s32 id) {
    bool isGot = false;
    s32 frame = 0;

    if (MR::isProductGameScene()) {
        frame = fn_802DEFF0(pNameObj, id, &isGot);
    }

    if (MR::isGrandStarInCurrentStageWithDeclarer(pNameObj->mName, id)) {
        ::setupColorGrandStar(pActor, isGot, frame);
    } else {
        ::setupColor(pActor, isGot, frame);
    }
}

void PowerStar::setupColorAtResultSequence(LiveActor* pActor, bool isGrandStar) {
    bool isGot = false;
    s32 frame = fn_802DF0C0(&isGot);

    if (isGrandStar) {
        ::setupColorGrandStar(pActor, isGot, frame);
    } else {
        ::setupColor(pActor, isGot, frame);
    }
}

void PowerStar::requestPointLight(const LiveActor* pActor, const NameObj* pNameObj, s32 id) {
    s32 frame = 0;

    if (MR::isProductGameScene()) {
        frame = fn_802DEFF0(pNameObj, id, nullptr);
    }

    ::requestPointLight(pActor, frame);
}

void PowerStar::requestPointLightAtResultSequence(const LiveActor* pActor) {
    ::requestPointLight(pActor, fn_802DF0C0(nullptr));
}

f32 PowerStar::getPowerStarWaitRotateSpeed() {
    return 3.0f;
}

s32 PowerStar::getBtpFrameCurrentStage(s32 id) {
    if (MR::isPowerStarGreenInCurrentStage(id)) {
        return 2;
    }

    return MR::isPowerStarBronzeInCurrentStage(id);
}

bool PowerStar::isCurrentStageKoopaVs3() {
    return MR::isStageKoopaVs3();
}

void PowerStar::initShadowPowerStar(LiveActor* pActor, bool isCylinder, f32 dropLength) {
    MR::invalidateShadowAll(pActor);
    MR::validateShadowGroup(pActor, isCylinder ? "円柱" : "通常");

    if (0.0f < dropLength) {
        MR::setShadowDropLength(pActor, isCylinder ? "本体(楕円柱)" : "本体", dropLength);
    }
}

#ifdef PETARI_NATIVE
void PowerStar::makeArchiveList(NameObjArchiveListCollector* pCollector, const JMapInfoIter& rIter) {
    if (MR::isPowerStarGetDemoWithLuigiCurrentGalaxy()) {
        pCollector->addArchive("LuigiNPC");
    }
}
#endif

void PowerStar::control() {
#ifdef PETARI_NATIVE
    {
        s32 state = 0;
        if (isNerve(GET_NERVE(PowerStar, PowerStarNrvWait))) {
            state = 1;
        } else if (isNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoRise)) || isNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoMove)) ||
                   isNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoBossRise)) || isNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoBossMove))) {
            state = 2;
        } else if (isNerve(GET_NERVE(PowerStar, PowerStarNrvStageClearDemo))) {
            state = 3;
        }
        MR::Native::publishActor("PowerStar", mPosition, -mGravity, state, state == 1 ? PETARI_ACTOR_READY : 0u);
    }
#endif
    if (!isNerve(GET_NERVE(PowerStar, PowerStarNrvWaitStartAppear))) {
        TVec3f jointPos;

        if (isNerve(GET_NERVE(PowerStar, PowerStarNrvStageClearDemo))) {
            MR::copyJointPos(mPowerStarModelObj, "PowerStar", &jointPos);
        } else {
            MR::copyJointPos(this, "PowerStar", &jointPos);
        }

        MR::requestPointLight(this, TVec3f(jointPos), lightColor[mColorFrame], 1.0f, -1.0f, -1);
    }
}

void PowerStar::calcAndSetBaseMtx() {
    TPos3f mtx2;
    TPos3f mtx;
    // FIXME
    mtx.makeRotate(TVec3f(0.0f, 1.0f, 0.0f), MR::toRadian(mRotation.y));

    mtx2.concat(_B8, mtx);
    mtx2.setTrans(mPosition);
    MR::setBaseTRMtx(this, mtx2);
}

bool PowerStar::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgStarPieceReflect(msg)) {
        return true;
    }

    return MR::isMsgJetTurtleAttack(msg);
}

bool PowerStar::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgIsRushTakeOver(msg)) {
        return true;
    }

    if (MR::isMsgAutoRushBegin(msg) && isNerve(GET_NERVE(PowerStar, PowerStarNrvWait)) && MR::getPlayerLife() > 0) {
        fn_8005BBE0(false);
        MR::stopSoundPlayer("SE_PV_BURN_RUN", 0);
        MR::stopSoundPlayer("SE_PV_NEEDLE_DAMAGE_RUN", 0);
        MR::startActionSound(this, "SyStarGet", -1, -1, -1);

        if (mIsGrandStar) {
            MR::requestGrandStarGetDemo();
        } else {
            MR::requestPowerStarGetDemo();
        }

        MR::endGalaxyCometEvent();

        if (mPowerStarId > 0) {
            GameSequenceFunction::setClearedPowerStarNum(mPowerStarId);
        }

        MR::makeMtxTR(mBaseMtx, *MR::getPlayerPos(), *MR::getPlayerRotate());
        setNerve(GET_NERVE(PowerStar, PowerStarNrvStageClearDemo));
        return true;
    }

    if (MR::isMsgUpdateBaseMtx(msg)) {
        MR::setPlayerBaseMtx(mBaseMtx);
        return true;
    }

    return false;
}

#ifdef PETARI_NATIVE
void PowerStar::initMapToolInfo(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    MR::getJMapInfoArg0NoInit(rIter, &mPowerStarId);
    MR::getJMapInfoArg1NoInit(rIter, &mIsGravityRise);
    MR::getJMapInfoArg2NoInit(rIter, &mIsKeepRotate);
    MR::getJMapInfoArg4NoInit(rIter, &mIsMapToolDemoPos);
    mAppearPosition.set(mPosition);
    mInitRotation.set(mRotation);
    MR::registerPowerStar(this, mPowerStarId);
    MR::joinToGroupArray(this, rIter, "\203\160\203\217\201\133\203\130\203\136\201\133\217\157\214\273\203\174\203\103\203\223\203\147\203\117\203\213\201\133\203\166", 0x10);

    if (mPowerStarId > 0) {
        if (!MR::hasPowerStarInCurrentStage(mPowerStarId)) {
            u32 frame;

            if (mIsGrandStar) {
                frame = 0;
            } else {
                frame = mIsGreenStar ? 2 : getBtpFrameCurrentStage(mPowerStarId);
            }

            mColorFrame = frame;
        } else {
            mColorFrame = 4;
        }
    }
}
#else
void PowerStar::initMapToolInfo(const JMapInfoIter& rIter) {
    MR::getJMapInfoArg0NoInit(rIter, &mPowerStarId);
    MR::getJMapInfoArg1NoInit(rIter, &mIsGravityRise);
    MR::getJMapInfoArg2NoInit(rIter, &mIsKeepRotate);
    MR::getJMapInfoArg4NoInit(rIter, &mIsMapToolDemoPos);

    if (!mIsGreenStar) {
        mIsAwake = MR::useStageSwitchAwake(this, rIter);
    }

    MR::registerPowerStar(this, mPowerStarId);
    MR::joinToGroupArray(this, rIter, "パワースター出現ポイントグループ", 16);

    if (mPowerStarId > 0 && MR::isProductGameScene()) {
        if (!MR::hasPowerStarInCurrentStage(mPowerStarId)) {
            if (fn_804D7EE0()) {
                mColorFrame = 1;
            } else {
                mColorFrame = mIsGreenStar ? 2 : 0;
            }
        } else if (MR::isPowerStarBronzeInCurrentStage(mPowerStarId) && !fn_804D7EE0()) {
            mColorFrame = 0;
        } else {
            mColorFrame = 4;
        }
    }
}
#endif

#ifdef PETARI_NATIVE
void PowerStar::initModel(const JMapInfoIter& rIter) {
    initModelManagerWithAnm(isGrandStar() ? "GrandStar" : "PowerStar", 0, false);

    if (mIsGrandStar) {
        ::setupColorGrandStar(this, mColorFrame == 4, mColorFrame);
    } else {
        ::setupColor(this, mColorFrame == 4, mColorFrame);
    }

    if (mIsGrandStar) {
        MtxPtr pMtx = (MtxPtr)&mBaseMtx;
        const char* pName = "\203\117\203\211\203\223\203\150\203\130\203\136\201\133\203\146\203\202\203\202\203\146\203\213";

        mPowerStarModelObj = MR::createModelObjIndirectMapObj(pName, mIsGrandStar ? "GrandStar" : "PowerStar", pMtx);

        ::setupColorGrandStar(mPowerStarModelObj, mColorFrame == 4, mColorFrame);
    } else {
        MtxPtr pMtx = (MtxPtr)&mBaseMtx;
        const char* pName = "\203\160\203\217\201\133\203\130\203\136\201\133\203\146\203\202\203\202\203\146\203\213";

        mPowerStarModelObj = MR::createModelObjNoSilhouettedMapObj(pName, mIsGrandStar ? "GrandStar" : "PowerStar", pMtx);

        ::setupColor(mPowerStarModelObj, mColorFrame == 4, mColorFrame);
    }

    MR::invalidateClipping(mPowerStarModelObj);
    mPowerStarModelObj->makeActorDead();

    MR::tryCreateMirrorActor(this, isGrandStar() ? "GrandStar" : "PowerStar");
}
#else
void PowerStar::initModel(const JMapInfoIter& rIter) {
    MR::initActor(this, rIter, mIsGrandStar ? "GrandStar" : "PowerStar", false);
    mAppearPosition.set(mPosition);
    mInitRotation.set(mRotation);

    if (mIsGrandStar) {
        ::setupColorGrandStar(this, mColorFrame == 4, mColorFrame);
    } else {
        ::setupColor(this, mColorFrame == 4, mColorFrame);
    }

    if (mIsGrandStar) {
        mPowerStarModelObj = MR::createModelObjIndirectMapObj("グランドスターデモモデル", mIsGrandStar ? "GrandStar" : "PowerStar", mBaseMtx);
        ::setupColorGrandStar(mPowerStarModelObj, mColorFrame == 4, mColorFrame);
    } else {
        mPowerStarModelObj = MR::createModelObjNoSilhouettedMapObj("パワースターデモモデル", mIsGrandStar ? "GrandStar" : "PowerStar", mBaseMtx);
        ::setupColor(mPowerStarModelObj, mColorFrame == 4, mColorFrame);
    }

    MR::invalidateClipping(mPowerStarModelObj);
    mPowerStarModelObj->makeActorDead();
    mSupportTicoModelObj = ::createDemoModel("デモ用サポートチコ", "SupportTico", nullptr, nullptr, mBaseMtx);

    if (mIsGrandStar && MR::isStageKoopaVs3()) {
        mPeachModelObj = ::createDemoModel("デモ用ピーチ", "Peach", "Demo", "PeachAnim", mBaseMtx);
        mTicoBabyModelObj = ::createDemoModel("デモ用ベビチコ", "TicoBaby", nullptr, "TicoBabyAnimVsKoopaLv3Galaxy", mBaseMtx);
    }

    MR::tryCreateMirrorActor(this, mIsGrandStar ? "GrandStar" : "PowerStar");
}
#endif

void PowerStar::initSensorGrandStar() {
    initHitSensor(6);
    TVec3f body1Offs = TVec3f(0.0f, 100.0f, 0.0f);
    const char* body1Name = "body1";
    MR::addHitSensorMtx(this, body1Name, POWER_STAR_SENSOR_TYPE, 8, 60.0f, getBaseMtx(), body1Offs);
    TVec3f body2Offs = TVec3f(-95.0f, 35.0f, 0.0f);
    const char* body2Name = "body2";
    MR::addHitSensorMtx(this, body2Name, POWER_STAR_SENSOR_TYPE, 8, 60.0f, getBaseMtx(), body2Offs);
    TVec3f body3Offs = TVec3f(-55.0f, -75.0f, 0.0f);
    const char* body3Name = "body3";
    MR::addHitSensorMtx(this, body3Name, POWER_STAR_SENSOR_TYPE, 8, 60.0f, getBaseMtx(), body3Offs);
    TVec3f body4Offs = TVec3f(55.0f, -75.0f, 0.0f);
    const char* body4Name = "body4";
    MR::addHitSensorMtx(this, body4Name, POWER_STAR_SENSOR_TYPE, 8, 60.0f, getBaseMtx(), body4Offs);
    TVec3f body5Offs = TVec3f(95.0f, 35.0f, 0.0f);
    const char* body5Name = "body5";
    MR::addHitSensorMtx(this, body5Name, POWER_STAR_SENSOR_TYPE, 8, 60.0f, getBaseMtx(), body5Offs);
    TVec3f body6Offs = TVec3f(0.0f, 0.0f, 0.0f);
    const char* body6Name = "body6";
    MR::addHitSensorMtx(this, body6Name, POWER_STAR_SENSOR_TYPE, 8, 80.0f, getBaseMtx(), body6Offs);
}

#ifdef PETARI_NATIVE
void PowerStar::initShadow(const JMapInfoIter& rIter) {
    if (!mIsGrandStar) {
        bool arg3 = false;
        MR::getJMapInfoArg3NoInit(rIter, &arg3);
        bool thing = arg3;
        MR::initShadowFromCSV(this, "Shadow");
        MR::invalidateShadowAll(this);
        MR::validateShadowGroup(this, thing ? "\211\176\222\214" : "\222\312\217\355");
    } else {
        MR::initShadowFromCSV(this, "Shadow");
    }
}
#else
void PowerStar::initShadow(const JMapInfoIter& rIter) {
    if (!mIsGrandStar) {
        bool isCylinder = false;
        MR::getJMapInfoArg3NoInit(rIter, &isCylinder);
        f32 dropLength = -1.0f;
        MR::getJMapInfoArg5NoInit(rIter, &dropLength);
        initShadowPowerStar(this, isCylinder, dropLength);
    } else {
        MR::setShadowDropDirectionPtrAll(this, &mGravity);
    }
}
#endif

void PowerStar::initPosture() {
    MR::calcGravity(this, mAppearPosition);
    TPos3f mtx;
    MR::makeMtxRotate(mtx, mInitRotation);

    if (!mIsKeepRotate) {
        TVec3f zDir;
        mtx.getZDir(zDir);

        TVec3f up = -mGravity;
        if (!MR::isSameDirection(up, zDir)) {
            MR::makeMtxUpFront(&_B8, up, zDir);
        } else {
            MR::makeMtxUpNoSupport(&_B8, up);
        }
    } else {
        _B8.set(mtx);
    }

    _B8.zeroTrans();
    mRotation.y = 0.0f;
}

void PowerStar::endAppearDemo() {
    MR::resetCameraLocalOffset();
    MR::endActorCamera(getAppearCameraActor(), getAppearCameraInfo(), false, 0);

    if (!mIsSkipAppearDemo) {
        MR::endDemo(this, ::cAppearDemoName);
    }

    MR::moveVolumeStageBGM(1.0f, 60);
    MR::moveVolumeSubBGM(1.0f, 60);
    setNerve(GET_NERVE(PowerStar, PowerStarNrvWait));
}

PowerStarAppearPoint* PowerStar::getNearestAppearPoint(const TVec3f& rPos) const {
    LiveActorGroup* pGroup = MR::getGroupFromArray(this);
    f32 minDist = FLOAT_MAX;
    PowerStarAppearPoint* pNearestAppearPoint = nullptr;

    for (int i = 0; i < pGroup->getObjNum(); i++) {
        LiveActor* pActor = pGroup->getActor(i);

        if (pActor != this) {
            f32 dist = rPos.distance(pActor->mPosition);

            if (dist < minDist) {
                pNearestAppearPoint = static_cast< PowerStarAppearPoint* >(pActor);
                minDist = dist;
            }
        }
    }

    return pNearestAppearPoint;
}

LiveActor* PowerStar::getAppearCameraActor() {
    if (mCameraActor == nullptr) {
        return this;
    }

    return mCameraActor;
}

ActorCameraInfo* PowerStar::getAppearCameraInfo() const {
    if (mCameraActor == nullptr) {
        return mCameraInfo;
    }

    return mCameraActor->mCameraInfo;
}

void PowerStar::requestAppearOrWait() {
    if (mIsInDemo) {
        if (mIsSkipAppearDemo) {
            MR::invalidateClipping(this);
            MR::requestMovementOn(this);
            if (mIsAppearBoss) {
                setNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoBossRise));
            } else {
                setNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoRise));
            }
        } else {
            requestAppear();
        }
    } else {
        if (MR::isStagePlayStarChance(mPowerStarId)) {
            MR::startStarChanceBGM2(true);
        }

        setNerve(GET_NERVE(PowerStar, PowerStarNrvWait));
    }
}

#pragma dont_inline on
void PowerStar::calcAppearDemoRiseTrans(TVec3f* pOutTrans, f32 height) const {
    if (mIsGravityRise) {
        MR::calcGravityVector(this, mInitPosition, pOutTrans, nullptr, 0);
        pOutTrans->scale(-height);
    } else {
        TVec3f up;
        up.y = height;
        up.x = 0.0f;
        up.z = 0.0f;
        _B8.mult(up, *pOutTrans);
    }

    pOutTrans->add(mInitPosition);
}
#pragma dont_inline off

const char* PowerStar::getStarGetAnimCameraName() const {
    if (mIsGrandStar && MR::isStageKoopaVs3()) {
        return ::cStageClearAnimNameKoopaVs3;
    }

    return mIsGrandStar ? "GrandStarGet" : "PowerStarGet";
}

void PowerStar::applyAppearDemoRiseTrans(const TVec3f& rStart, f32 radius, f32 rate) {
    JMAVECLerp(rStart, mAppearPosition, mPosition, rate);
    TVec3f startHorizon;
    MR::vecKillElement(rStart, mGravity, &startHorizon);
    TVec3f appearHorizon;
    MR::vecKillElement(mAppearPosition, mGravity, &appearHorizon);
    f32 distance = 0.5f * PSVECDistance(startHorizon, appearHorizon);

    radius = ::clampRadius(distance, radius, 5000.0f);
    TVec3f offset(0.0f, 0.0f, 0.0f);
    offset.y = radius * MR::sin(PI * rate);
    _B8.mult(offset, offset);
    mPosition.add(offset);
}

void PowerStar::endAppearDemoMove() {
    mPosition.set(mAppearPosition);

    if (MR::isInWater(this, TVec3f(0.0f, 0.0f, 0.0f))) {
        MR::startActionSound(this, "OjPowStarMoveEndW", -1, -1, -1);
    } else {
        MR::startActionSound(this, "OjPowStarMoveEnd", -1, -1, -1);
    }
}

void PowerStar::processWait(f32 speed) {
    mRotation.y = MR::repeat(mRotation.y + speed, 0.0f, 360.0f);

    if (mIsGrandStar) {
        if (MR::changeShowModelFlagSyncNearClipping(this, 250.0f)) {
            MR::onDrawEffect(this);
        } else {
            MR::offDrawEffect(this);
        }
    }

    if (!MR::isPowerStarGetDemoActive()) {
        if (mIsGreenStar) {
            MR::startActionSound(this, "ExistGreen", -1, -1, -1);
        } else {
            startExistLevelSound();
        }
    }
}

void PowerStar::calcStageClearDemoMtx() {
    if (!MR::tryFindLinkNamePos(this, "スターゲットデモ座標", mBaseMtx)) {
        if (mIsMapToolDemoPos) {
            MR::makeMtxTR(mBaseMtx, mCameraActor);
            mBaseMtx.zeroTrans();
        } else {
            mBaseMtx.set(_B8);
        }

        mBaseMtx.setTrans(mPosition);
    }
}

void PowerStar::startExistLevelSound() {
    if (MR::isInWater(this, TVec3f(0.0f, 0.0f, 0.0f))) {
        MR::startActionSound(this, "OjLvPowStarExistW", -1, -1, -1);
    } else {
        MR::startActionSound(this, "OjLvPowStarExist", -1, -1, -1);
    }
}

void PowerStar::beginAppearDemo() {
    MR::showModelIfHidden(this);

    if (MR::isStagePlayStarChance(mPowerStarId)) {
        MR::startStarChanceBGM2(false);
    }

    MR::moveVolumeStageBGM(0.0f, 5);
    MR::moveVolumeSubBGM(0.0f, 5);
    char name[64];
    MR::startActorCameraTargetOther(getAppearCameraActor(), getAppearCameraInfo(), CameraTargetArg(this), 0);
    mPosition.set(mInitPosition);
    MR::emitEffect(this, ::getEffectNameBronze(name, sizeof(name), "Light", mColorFrame, mIsGrandStar));
}

void PowerStar::exeWaitStartAppear() {
}

void PowerStar::exeAppearDemoRise() {
    if (MR::isFirstStep(this)) {
        beginAppearDemo();
    }

    startExistLevelSound();
    calcAppearDemoRiseTrans(&mPosition, MR::calcNerveEaseOutValue(this, 60, 0.0f, 300.0f));
    mRotation.y = MR::repeat(mRotation.y + 10.0f, 0.0f, 360.0f);

    if (MR::isStep(this, 80)) {
        setNerve(GET_NERVE(PowerStar, PowerStarNrvAppearDemoMove));
    }
}

void PowerStar::exeAppearDemoMove() {
    if (MR::isFirstStep(this)) {
        MR::startActionSound(this, "SyPowStarAppear", -1, -1, -1);
    }

    f32 speed = 20.0f;

    if (MR::isLessStep(this, 120)) {
        TVec3f start;
        calcAppearDemoRiseTrans(&start, 300.0f);
        applyAppearDemoRiseTrans(start, 300.0f, getNerveStep() / 120.0f);
    } else if (MR::isStep(this, 120)) {
        endAppearDemoMove();
    } else {
        startExistLevelSound();
        speed = MR::getEaseOutValue((getNerveStep() - 120) / 90.0f, 20.0f, mIsGrandStar ? 2.0f : 3.0f, 1.0f);
    }

    mRotation.y = MR::repeat(mRotation.y + speed, 0.0f, 360.0f);

    if (MR::isStep(this, 210)) {
        endAppearDemo();
    }
}

void PowerStar::exeAppearDemoBossRise() {
    if (MR::isFirstStep(this)) {
        beginAppearDemo();
        MR::startActionSound(this, "AppearBossFormer", -1, -1, -1);
    }

    if (MR::isStep(this, 172)) {
        MR::startActionSound(this, "AppearBossLatter", -1, -1, -1);
    }

    applyAppearDemoRiseTrans(mInitPosition, 700.0f, 0.5f * MR::calcNerveEaseOutRate(this, 150));
    mRotation.y = MR::repeat(mRotation.y + 15.0f, 0.0f, 360.0f);
    MR::setNerveAtStep(this, GET_NERVE(PowerStar, PowerStarNrvAppearDemoBossMove), 150);
}

void PowerStar::exeAppearDemoBossMove() {
    f32 speed = 15.0f;

    if (MR::isStep(this, 22)) {
        MR::startActionSound(this, "AppearBossLatter", -1, -1, -1);
    }

    if (MR::isLessStep(this, 150)) {
        applyAppearDemoRiseTrans(mInitPosition, 700.0f, 0.5f + 0.5f * MR::calcNerveEaseOutRate(this, 150));
    } else if (MR::isStep(this, 150)) {
        endAppearDemoMove();
    } else {
        startExistLevelSound();
        speed = MR::getEaseOutValue((getNerveStep() - 150) / 90.0f, 15.0f, mIsGrandStar ? 2.0f : 3.0f, 1.0f);
    }

    mRotation.y = MR::repeat(mRotation.y + speed, 0.0f, 360.0f);

    if (MR::isStep(this, 240)) {
        endAppearDemo();
    }
}

void PowerStar::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::validateClipping(this);
        MR::validateHitSensors(this);
        char name[64];
        MR::emitEffect(this, ::getEffectName(name, sizeof(name), "Light", mColorFrame, mIsGrandStar));
    }

    f32 speed = mIsGrandStar ? 2.0f : 3.0f;
    processWait(speed);
}







void PowerStar::exeStageClearDemo() {
    if (MR::isFirstStep(this)) {
#ifdef PETARI_NATIVE
        petari_milestone(mIsGrandStar ? "GrandStar.Get" : "PowerStar.Get");
        petari_progress_star_get(mIsGrandStar ? 1 : mPowerStarId, mIsGrandStar ? 1 : 0);
#endif
        MR::invalidateClipping(this);

        if (mIsGreenStar) {
            fn_802654A0();
        }

        const char* pCameraName = getStarGetAnimCameraName();

        if (MR::isPlayerElementModeYoshi()) {
            pCameraName = "YoshiPowerStarGet";

            if (mIsGrandStar) {
                pCameraName = "YoshiGrandStarGet";
            }
        }

        MR::startAnimCameraTargetSelf(mPowerStarModelObj, mCameraInfo, pCameraName, 0, false, 1.0f);
    }

    if (MR::isStep(this, 1)) {
        calcStageClearDemoMtx();
        char name[64];
        MR::forceDeleteEffect(this, ::getEffectName(name, sizeof(name), "Light", mColorFrame, mIsGrandStar));
        MR::hideModelIfShown(this);
        MR::startBckPlayer(getStarGetAnimCameraName(), (const char*)nullptr);
        const char* pAnimName = getStarGetAnimCameraName();
        ModelObj* pModel = mPowerStarModelObj;
        pModel->makeActorAppeared();
        MR::startAction(pModel, pAnimName);
        char effectName[64];
        MR::emitEffect(mPowerStarModelObj, ::getEffectNameBronze(effectName, sizeof(effectName), mIsGrandStar ? "GrandStarGet" : "PowerStarGet", mColorFrame, false));
        bool isSupportPlay = MR::isSupportPlayActive();

        if (mIsGrandStar && MR::isStageKoopaVs3()) {
            pModel = mPeachModelObj;
            pModel->makeActorAppeared();
            MR::startAction(pModel, ::cStageClearAnimNameKoopaVs3);
            pModel = mTicoBabyModelObj;
            pModel->makeActorAppeared();
            MR::startAction(pModel, ::cStageClearAnimNameKoopaVs3);

            if (isSupportPlay) {
                pModel = mSupportTicoModelObj;
                pModel->makeActorAppeared();
                MR::startAction(pModel, ::cStageClearAnimNameKoopaVs3);
            }
        } else if (isSupportPlay) {
            const char* pSupportName = getStarGetAnimCameraName();
            pModel = mSupportTicoModelObj;
            pModel->makeActorAppeared();
            MR::startAction(pModel, pSupportName);
        }

        MR::startStarPointerModePowerStarGetDemo(this);
#ifndef PETARI_NATIVE
        MR::sendMsgToAllLiveActor(0x82, this);  // num駻o G2 : l'駭um駻ation Mac reste celle de G1
#endif
    }
}

PowerStar::~PowerStar() {
}
