#include <cstdio>
#include <cstdlib>
namespace { template<class P> void diagUnsupported(P* p, const char* why) {
    if (std::getenv("PETARI_DIAG_PLACEMENT")) { static int seen = 0; if (seen++ < 20) std::fprintf(stderr, "[diag-kuribo] interaction non prevue, code G1 : %s\n", why); return; }
    p->unsupportedInteraction(why);
} }
#include "KuriboProfile.hpp"
#include "NativeCompositionGenerated.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeKuriboInteraction.hpp"
#include "KuriboInteractionPolicy.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/LiveActor/ActorStateKeeper.hpp"
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include "Game/Enemy/Kuribo.hpp"
#include "Game/Enemy/ItemGenerator.hpp"
#include "Game/Enemy/WalkerStateChase.hpp"
#include "Game/Enemy/WalkerStateFindPlayer.hpp"
#include "Game/Enemy/WalkerStateParam.hpp"
#include "Game/Enemy/WalkerStateStagger.hpp"
#include "Game/Enemy/WalkerStateWander.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/Air.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/ActorStateUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/BaseMatrixFollowTargetHolder.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/NativeActorObserve.hpp"
#include "Game/Util/StarPointerUtil.hpp"
#include "Game/Util/VectorUtil.hpp"
#include <revolution/mtx.h>

void Kuribo_FORCE_MATCH_SDATA2() {
    (void)1.0f;
    (void)0.0f;
    (void)0.5f;
    (void)3.0f;
    (void)2.0f;
}

namespace {
    class KuriboParam {
    public:
        KuriboParam(bool g2=false);

        WalkerStateParam mStateParam;                 // 0x00
        WalkerStateStaggerParam mStaggerParam;        // 0x18
        WalkerStateFindPlayerParam mFindPlayerParam;  // 0x48
        WalkerStateChaseParam mChaseParam;            // 0x54
        WalkerStateWanderParam mWanderParam;          // 0x68
    };

    KuriboParam::KuriboParam(bool g2) {
        mStateParam.mGravityAccel = 1.5f;
        mStateParam.mAirFriction = 0.99f;
        mStateParam.mGroundFriction = 0.93f;
        mStateParam.mPlayerNearDistance = 1000.0f;
        mStateParam.mPlayerSightFanDegreeH = 70.0f;
        mStateParam.mPlayerSightFanDegreeV = 30.0f;
        mWanderParam.mSpeed = 0.2f;
        mWanderParam.mWaitTime = 120;
        mWanderParam.mWalkTime = 120;
        mWanderParam.mTurnMaxRateDegree = 3.0f;
        mChaseParam.mChaseSpeed = g2 ? 0.6f : 0.4f;
        mFindPlayerParam.mTurnMaxRateDegree = 5.0f;
        mFindPlayerParam.mJumpVelocity = 20.0f;
    }

    static KuriboParam sParam;
    static KuriboParam sParamG2(true);
};  // namespace

namespace NativeOriginalKuribo {
bool usesG2WalkerParams(const WalkerStateParam* p){return p==&::sParamG2.mStateParam;}
}

namespace NrvKuribo {
    NEW_NERVE_ONEND(KuriboNrvNonActive, Kuribo, NonActive, NonActive);
    NEW_NERVE(KuriboNrvAppearFromBox, Kuribo, AppearFromBox);
    NEW_NERVE(KuriboNrvBlow, Kuribo, Blow);
    NEW_NERVE(KuriboNrvBlowLand, Kuribo, BlowLand);
    NEW_NERVE(KuriboNrvWander, Kuribo, Wander);
    NEW_NERVE(KuriboNrvFindPlayer, Kuribo, FindPlayer);
    NEW_NERVE(KuriboNrvChase, Kuribo, Chase);
    NEW_NERVE(KuriboNrvAttackSuccess, Kuribo, AttackSuccess);
    NEW_NERVE_ONEND(KuriboNrvBindStarPointer, Kuribo, BindStarPointer, BindStarPointer);
    NEW_NERVE(KuriboNrvStagger, Kuribo, Stagger);
    NEW_NERVE(KuriboNrvFlatDown, Kuribo, FlatDown);
    NEW_NERVE(KuriboNrvHipDropDown, Kuribo, HipDropDown);
    NEW_NERVE(KuriboNrvPressDown, Kuribo, PressDown);
    NEW_NERVE(KuriboNrvBlowDown, Kuribo, BlowDown);
};  // namespace NrvKuribo

namespace {
namespace G2=NativeKuriboInteraction;
using G2State=G2::Detail::State;
class G2Dead final:public Nerve {void execute(Spine*)const override {} }; // Source801BB260 is exactly blr.
const G2Dead g2Dead;
G2State g2State(const Kuribo& a){
#define STATE(n,s) if(a.isNerve(GET_NERVE(Kuribo,n)))return G2State::s
 STATE(KuriboNrvNonActive,NonActive);STATE(KuriboNrvAppearFromBox,AppearFromBox);STATE(KuriboNrvBlowLand,BlowLand);
 STATE(KuriboNrvBlow,Blow);STATE(KuriboNrvWander,Wander);STATE(KuriboNrvFindPlayer,Find);STATE(KuriboNrvChase,Chase);
 STATE(KuriboNrvAttackSuccess,AttackSuccess);STATE(KuriboNrvBindStarPointer,BindStarPointer);STATE(KuriboNrvStagger,Stagger);
 STATE(KuriboNrvFlatDown,Flat);STATE(KuriboNrvHipDropDown,Hip);STATE(KuriboNrvPressDown,Press);STATE(KuriboNrvBlowDown,BlowDown);
#undef STATE
 if(a.isNerve(&g2Dead))return G2State::Dead;return G2State::Unknown;
}
bool g2Flat(Kuribo& a,u32 msg,HitSensor* sender,HitSensor* receiver,bool hip){
 G2::checkSensors(a,receiver,sender);
 if(MR::isSensorEnemyAttack(receiver)||(!hip&&!a.isEnableStamp()))return false;
 if(!G2::Detail::requestDead(g2State(a)))return false;
 G2::preflightAward(a,G2::ItemAction::Stomp);
 if(!a.requestDead())return false;
 G2::saveUpsideDown(a,a.isUpsideDown());
 if(hip)a.setNerve(GET_NERVE(Kuribo,KuriboNrvHipDropDown));else a.setNerve(GET_NERVE(Kuribo,KuriboNrvFlatDown));MR::offBind(&a);
 // Score source begins with real owner existence. G2::check/preflight rejected any Score owner already.
 G2::check(a,"source score-null branch after flat/hip");
 OSReport("[native-kuribo-contact] kind=%s msg=%u actor=%p sender=%p receiver=%p scoreOwnerAbsent=1\n",hip?"hip":"flat",msg,&a,sender,receiver);
 return true;
}
bool g2Stagger(Kuribo& a,HitSensor* sender,HitSensor* receiver){
 G2::checkSensors(a,receiver,sender);if(!G2::Detail::punch(g2State(a)))return false;
 a.mStateStagger->setPunchDirection(sender,receiver);G2::resetStagger(a);a.setNerve(GET_NERVE(Kuribo,KuriboNrvStagger));return true;
}
bool g2Blow(Kuribo& a,u32 msg,HitSensor* sender,HitSensor* receiver){
 G2::checkSensors(a,receiver,sender);if(!G2::Detail::blow(g2State(a)))return false;
 G2::preflightAward(a,G2::ItemAction::Hit);
 MR::deleteEffectAll(&a);MR::setVelocityBlowAttack(&a,sender,receiver,36.0f,30.0f,4);a.setNerve(GET_NERVE(Kuribo,KuriboNrvBlowDown));
 G2::check(a,"source score-null branch after blow");
 OSReport("[native-kuribo-contact] kind=blow msg=%u actor=%p sender=%p receiver=%p scoreOwnerAbsent=1\n",msg,&a,sender,receiver);return true;
}
}

Kuribo::Kuribo(const char* pName)
    : LiveActor(pName), mScaleController(nullptr), mItemGenerator(nullptr), mStateWander(nullptr), mStateFindPlayer(nullptr),
      mBindStarPointer(nullptr), mStateStagger(nullptr), mStateChase(nullptr), _A8(0.0f, 0.0f, 0.0f, 1.0f), _B8(0, 0, 1), _C4(0), _C5(1) {
}

void Kuribo::init(const JMapInfoIter& rIter) {
#ifdef PETARI_NATIVE
    if(NativeOriginalStageComposition::requested()&&MR::isValidInfo(rIter))NativeCompositionGenerated::bindKuribo(*this,rIter);
    if (mNativeG2Profile) {
        mNativeG2Profile->initCommon(rIter);
        MR::makeQuatAndFrontFromRotate(&_A8, &_B8, this);
        if (MR::isValidInfo(rIter)) MR::getJMapInfoArg0WithInit(rIter, &_C4);
        if (!_C4) { MR::onCalcGravity(this); MR::calcGravity(this); }
        else { MR::offCalcGravity(this); TVec3f up; MR::getUpVecFromQuat(&up,_A8); mGravity.set(up); }
        mScaleController = new AnimScaleController(nullptr);
        initNerve(GET_NERVE(Kuribo, KuriboNrvWander));
        mSpine->initStateKeeper(4);
        initState();
        initAppearState(rIter);
        MR::addBaseMatrixFollowTarget(this,rIter,nullptr,nullptr);
        MR::setGroupClipping(this,rIter,32);
        // Source SyncAppear on the validated absent SW_APPEAR branch.
        makeActorAppeared();
        mNativeG2Profile->initTarget();
        if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::finishKuribo(*mNativeG2Profile);
        return;
    }
    const char* original=std::getenv("PETARI_NATIVE_MARIO_ORIGINAL_TERRAIN");
    if(original&&!std::strcmp(original,"1")&&MR::isEqualStageName("IslandFleetGalaxy")){
        std::fputs("[native-original-kuribo] REFUSED unbound G2 placement before init effects\n",stderr);
        std::abort();
    }
#endif
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("Kuribo", nullptr, false);
    MR::connectToSceneEnemy(this);
    MR::initLightCtrl(this);
    MR::makeQuatAndFrontFromRotate(&_A8, &_B8, this);
    if (MR::isValidInfo(rIter)) {
        MR::getJMapInfoArg0WithInit(rIter, &_C4);
    }

    if (!_C4) {
        MR::onCalcGravity(this);
        MR::calcGravity(this);
    } else {
        MR::offCalcGravity(this);
        TVec3f v8;
        MR::getUpVecFromQuat(&v8, _A8);
        mGravity.set(v8);
    }

    mScaleController = new AnimScaleController(nullptr);
    mItemGenerator = new ItemGenerator();
    MR::initStarPointerTarget(this, 70.0f * mScale.y, TVec3f(0.0f, 75.0f * mScale.y, 0.0f));
    initSound(4, false);
    if (MR::isEqualStageName("KoopaBattleVs2Galaxy")) {
        MR::setSeVersion(this, 1);
    } else {
        MR::setSeVersion(this, 0);
    }

    initBinder((70.0f * mScale.y), (70.0f * mScale.y), 0);
    initEffectKeeper(1, nullptr, false);
    initSensor();
    MR::initShadowVolumeSphere(this, 60.0f);
    initState();
    initNerve(GET_NERVE(Kuribo, KuriboNrvWander));
    initAppearState(rIter);
    MR::declareStarPiece(this, 3);
    MR::declareCoin(this, 1);
    MR::addBaseMatrixFollowTarget(this, rIter, nullptr, nullptr);
    if (MR::isValidInfo(rIter)) {
        MR::setGroupClipping(this, rIter, 32);
    }

    MR::useStageSwitchWriteDead(this, rIter);
    MR::useStageSwitchSleep(this, rIter);
    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::syncStageSwitchAppear(this);
        makeActorDead();
    } else {
        makeActorAppeared();
    }
}

void Kuribo::initAfterPlacement() {
    MR::turnQuatUpToGravity(&_A8, _A8, this);
    MR::trySetMoveLimitCollision(this);
}

void Kuribo::initState() {
    auto& param = mNativeG2Profile ? ::sParamG2 : ::sParam;
    mStateFindPlayer = new WalkerStateFindPlayer(this, &_B8, &param.mStateParam, &param.mFindPlayerParam);
    mBindStarPointer = new WalkerStateBindStarPointer(this, mScaleController);
    mStateStagger = mNativeG2Profile ? G2::makeStagger(*this,&_B8,&param.mStateParam,&param.mStaggerParam) : new WalkerStateStagger(this, &_B8, &param.mStateParam, &param.mStaggerParam);
    mStateWander = new WalkerStateWander(this, &_B8, &param.mStateParam, &param.mWanderParam);
    mStateChase = new WalkerStateChase(this, &_B8, &param.mStateParam, &param.mChaseParam);
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){
        mStateStagger->init();
        mSpine->mStateKeeper->addState(mStateStagger,GET_NERVE(Kuribo,KuriboNrvStagger),"Stagger");
        mBindStarPointer->init();
        mSpine->mStateKeeper->addState(mBindStarPointer,GET_NERVE(Kuribo,KuriboNrvBindStarPointer),"SupportFreeze");
    }
#endif
}

void Kuribo::initSensor() {
    f32 y_scale = mScale.y;
    initHitSensor(2);
    MR::addHitSensor(this, mNativeG2Profile ? "Body" : "body", ATYPE_KURIBO, 8, 75.0f * y_scale, TVec3f(0.0f, 75.0f * y_scale, 0.0f));
    MR::addHitSensor(this, mNativeG2Profile ? "Attack" : "attack", ATYPE_ENEMY_ATTACK, 8, 45.0f * y_scale, TVec3f(0.0f, 75.0f * y_scale, 0.0f));
}

void Kuribo::initAppearState(const JMapInfoIter& rIter) {
    s32 state = -1;
    if (MR::isValidInfo(rIter)) {
        MR::getJMapInfoArg1NoInit(rIter, &state);
    }

    switch (state) {
    case -1:
        setNerve(GET_NERVE(Kuribo, KuriboNrvWander));
        break;
    case 0:
        setNerve(GET_NERVE(Kuribo, KuriboNrvAppearFromBox));
        _A8.getZDir(_B8);
        break;
    }
}

void Kuribo::makeActorAppeared() {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){mNativeG2Profile->checkCurrent("appearance owner/avatar");LiveActor::makeActorAppeared();return;}
#endif
    LiveActor::makeActorAppeared();
    mItemGenerator->setTypeStarPeace(3);
}

void Kuribo::makeActorDead() {
    LiveActor::makeActorDead();
}

void Kuribo::kill() {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){
        G2::check(*this,"source kill before effects");
        if(MR::isValidSwitchDead(this))MR::onSwitchDead(this);
        MR::emitEffect(this,"DeathSmokeKuribo");G2::play(*this,"EmExplodeS");setNerve(&g2Dead);LiveActor::kill();return;
    }
#endif
    if (MR::isValidSwitchDead(this)) {
        MR::onSwitchDead(this);
    }

    MR::emitEffect(this, "DeathSmokeKuribo");
    MR::startSoundSeVer(this, "SE_EM_EXPLODE_S");
    if (_C5) {
        mItemGenerator->generate(this);
    }

    LiveActor::kill();
}

void Kuribo::control() {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){G2::check(*this,"control owner/avatar");++mNativeG2Profile->controls;}
#endif
#ifdef PETARI_NATIVE
    MR::Native::publishActor("Goomba", mPosition, -mGravity, 0, PETARI_ACTOR_HOSTILE);
#endif
    mScaleController->updateNerve();
    if (_C4) {
        MR::calcGravityOrZero(this);
    }

    MR::blendQuatFromGroundAndFront(&_A8, this, _B8, 0.05f, 0.5f);
    if (!isNerve(GET_NERVE(Kuribo, KuriboNrvBindStarPointer))) {
        TVec3f v3(0, 0, 0);
        if (MR::calcVelocityAreaOrRailMoveOnGround(&v3, this)) {
            MR::addVelocity(this, v3 * 0.05f);
        }
    }

    if (!tryDead()) {
        if (tryPointBind()) {
            return;
        }
    }
#ifdef PETARI_NATIVE
    if(mNativeG2Profile&&(mNativeG2Profile->controls<=8||mNativeG2Profile->controls%60==0))
        std::printf("[native-original-kuribo-control] generation=%llu calls=%llu actor=%p p=(%.9g,%.9g,%.9g) v=(%.9g,%.9g,%.9g) gravity=(%.9g,%.9g,%.9g) binderGround=%d onGround=%d wander=%d nonActive=%d step=%d\n",
          mNativeG2Profile->generation,mNativeG2Profile->controls,this,
          mPosition.x,mPosition.y,mPosition.z,mVelocity.x,mVelocity.y,mVelocity.z,mGravity.x,mGravity.y,mGravity.z,
          MR::isBindedGround(this),MR::isOnGround(this),isNerve(GET_NERVE(Kuribo,KuriboNrvWander)),
          isNerve(GET_NERVE(Kuribo,KuriboNrvNonActive)),getNerveStep());
#endif
}

void Kuribo::calcAndSetBaseMtx() {
    MR::setBaseTRMtx(this, _A8);
    TVec3f scale = mScaleController->_C * mScale;
    MR::setBaseScale(this, scale);
}

void Kuribo::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){G2::check(*this,"attack owner/avatar");
        if(MR::isSensorPlayer(pReceiver))G2::checkSensors(*this,pSender,pReceiver);
        if(MR::isSensorEnemy(pReceiver)||MR::isSensorNpc(pReceiver))diagUnsupported(mNativeG2Profile, "non-Mario enemy/NPC contact outside current normal profile");}
#endif
    if ((!MR::isSensorType(pSender, ATYPE_KURIBO) || (isEnableAttack() || !MR::isSensorPlayer(pReceiver)) && !MR::isSensorEnemy(pReceiver) ||
         !isEnablePushMove() || !MR::sendMsgPushAndKillVelocityToTarget(this, pReceiver, pSender)) &&
        isEnableAttack() && MR::isSensorPlayer(pReceiver) && MR::isSensorEnemyAttack(pSender)) {
        if (!MR::isPlayerHipDropFalling() && MR::sendMsgEnemyAttack(pReceiver, pSender)) {
            requestAttackSuccess();
        } else {
            MR::sendMsgPush(pReceiver, pSender);
        }
    }
}

bool Kuribo::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){
        G2::check(*this,"normal player message before effects");
        if(MR::isMsgLockOnStarPieceShoot(msg))return true;
        if(MR::isMsgStarPieceAttack(msg))diagUnsupported(mNativeG2Profile, "projectile StarPiece backend/shooting not adopted");
        if(MR::isMsgPlayerTrample(msg))return g2Flat(*this,msg,pSender,pReceiver,false);
        if(MR::isMsgJetTurtleAttack(msg)||MR::isMsgFireBallAttack(msg)||MR::isMsgInvincibleAttack(msg))diagUnsupported(mNativeG2Profile, "projectile/transformed player attack");
        if(MR::isMsgPlayerHipDrop(msg))return g2Flat(*this,msg,pSender,pReceiver,true);
        if(MR::isMsgPlayerHitAll(msg))return isEnableKick()?g2Blow(*this,msg,pSender,pReceiver):g2Stagger(*this,pSender,pReceiver);
        return false;
    }
#endif
    if (MR::isMsgLockOnStarPieceShoot(msg)) {
        return true;
    }

    if (MR::isMsgStarPieceAttack(msg)) {
        return requestStagger(pSender, pReceiver);
    }

    if (MR::isMsgPlayerTrample(msg)) {
        return requestFlatDown(pSender, pReceiver);
    }

    if (MR::isMsgJetTurtleAttack(msg) || MR::isMsgFireBallAttack(msg) || MR::isMsgInvincibleAttack(msg)) {
        return requestBlowDown(pSender, pReceiver);
    }

    if (MR::isMsgPlayerHipDrop(msg)) {
        return requestHipDropDown(pSender, pReceiver);
    }

    if (MR::isMsgPlayerHitAll(msg)) {
        if (!isEnableKick()) {
            return requestStagger(pSender, pReceiver);
        }

        return requestBlowDown(pSender, pReceiver);
    }

    return false;
}

bool Kuribo::receiveMsgEnemyAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "receiveMsgEnemyAttack");
#endif
    if (MR::isMsgToEnemyAttackShockWave(msg)) {
        return requestStagger(pSender, pReceiver);
    }

    if (MR::isMsgToEnemyAttackTrample(msg)) {
        return requestPressDown();
    }

    if (MR::isMsgExplosionAttack(msg)) {
        return requestBlowDown(pSender, pReceiver);
    }

    if (MR::isMsgToEnemyAttackBlow(msg)) {
        return requestBlowDown(pSender, pReceiver);
    }

    return false;
}

bool Kuribo::receiveMsgPush(HitSensor* pSender, HitSensor* pReceiver) {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){G2::check(*this,"normal push before effects");
        if(MR::isSensorEnemyAttack(pReceiver))return false;
        if(MR::isSensorPlayer(pSender))G2::checkSensors(*this,pReceiver,pSender);
        else if(MR::isSensorEnemy(pSender)||MR::isSensorRide(pSender)||MR::isSensorNpc(pSender))diagUnsupported(mNativeG2Profile, "foreign enemy/ride/NPC push");}
#endif
    if (MR::isSensorEnemyAttack(pReceiver)) {
        return false;
    }

    if (MR::isSensorEnemy(pSender) || (MR::isSensorRide(pSender) || (!isEnableAttack() && MR::isSensorPlayer(pSender)))) {
        if (isEnablePushMove()) {
            MR::addVelocityFromPush(this, 1.5f, pSender, pReceiver);
            return true;
        }
    }

    return false;
}

bool Kuribo::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile){
        G2::check(*this,"normal other-message before effects");
        if(MR::isMsgInhaleBlackHole(msg))diagUnsupported(mNativeG2Profile, "black-hole source caller outside normal contact profile");
        if(MR::isMsgPlayerKick(msg)&&isEnableKick())return g2Blow(*this,msg,pSender,pReceiver);
        return false;
    }
#endif
    if (MR::isMsgInhaleBlackHole(msg)) {
        mItemGenerator->setTypeNone();
        kill();
        return true;
    }

    if (MR::isMsgPlayerKick(msg) && isEnableKick()) {
        return requestBlowDown(pSender, pReceiver);
    }

    return false;
}

bool Kuribo::requestDead() {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile)G2::check(*this,"requestDead before effects");
#endif
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvNonActive)) || isNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvPressDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvBlowDown))) {
        return false;
    }

    MR::deleteEffectAll(this);
    MR::clearHitSensors(this);
    MR::invalidateHitSensors(this);
    return true;
}

bool Kuribo::requestFlatDown(HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    if (MR::isSensorEnemyAttack(pReceiver)) {
        return false;
    }

    if (!isEnableStamp()) {
        return false;
    }

    if (!requestDead()) {
        return false;
    }

    MR::startSoundSeVer(this, "SE_EM_STOMPED_S");
    if (isUpsideDown()) {
        MR::startAction(this, "FlatDownReverse");
    } else {
        MR::startAction(this, "FlatDown");
    }

    setNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown));
    MR::offBind(this);
    mItemGenerator->setTypeCoin(1);
    return true;
}

bool Kuribo::requestHipDropDown(HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    if (!requestDead()) {
        return false;
    }

    if (MR::isSensorEnemyAttack(pReceiver)) {
        return false;
    }

    MR::startSoundSeVer(this, "SE_EM_STOMPED_S");
    if (isUpsideDown()) {
        MR::startAction(this, "HipDropDownReverse");
    } else {
        MR::startAction(this, "HipDropDown");
    }

    setNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown));
    MR::offBind(this);
    mItemGenerator->setTypeCoin(1);
    return true;
}

bool Kuribo::requestPressDown() {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    if (!requestDead()) {
        return false;
    }

    MR::startSoundSeVer(this, "SE_EM_STOMPED_S");
    if (isUpsideDown()) {
        MR::startAction(this, "HipDropDownReverse");
    } else {
        MR::startAction(this, "HipDropDown");
    }

    setNerve(GET_NERVE(Kuribo, KuriboNrvPressDown));
    MR::zeroVelocity(this);
    MR::offBind(this);
    mItemGenerator->setTypeStarPeace(3);
    return true;
}

bool Kuribo::requestStagger(HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    if (isEnablePanch()) {
        mStateStagger->setPunchDirection(pSender, pReceiver);
        setNerve(GET_NERVE(Kuribo, KuriboNrvStagger));
        return true;
    }

    return false;
}

bool Kuribo::requestBlowDown(HitSensor* pSender, HitSensor* pReceiver) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    if (!isEnablePanch()) {
        return false;
    }

    MR::deleteEffectAll(this);
    MR::setVelocityBlowAttack(this, pSender, pReceiver, 36.0f, 30.0f, 4);
    setNerve(GET_NERVE(Kuribo, KuriboNrvBlowDown));
    mItemGenerator->setTypeStarPeace(3);
    return true;
}

bool Kuribo::requestAttackSuccess() {
    if(mNativeG2Profile)G2::check(*this,"attack success before effects");
    if (isEnableAttack()) {
        mScaleController->stopAndReset();
        MR::deleteEffectAll(this);
        setNerve(GET_NERVE(Kuribo, KuriboNrvAttackSuccess));
        return true;
    }
    return false;
}

void Kuribo::onNoGravitySupport() {
    _C4 = 1;
    MR::offCalcGravity(this);
}

void Kuribo::setUp(const TVec3f& a1, const TQuat4f& a2, const TVec3f& a3) {
    mPosition.set(a1);
    mVelocity.set(a3);
    _A8.x = a2.x;
    _A8.y = a2.y;
    _A8.z = a2.z;
    _A8.w = a2.w;
    _A8.getZDir(_B8);
}

void Kuribo::appearBlowed(const TVec3f& a1, const TQuat4f& a2, const TVec3f& a3) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    setUp(a1, a2, a3);
    setNerve(GET_NERVE(Kuribo, KuriboNrvBlow));
    MR::startAction(this, "Blow");
    appear();
    if (_C4) {
        MR::calcGravityOrZero(this);
    }
}

void Kuribo::appearHipDropped(const TVec3f& a1, const TQuat4f& a2) {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "unadopted legacy request/spawn entry");
    setUp(a1, a2, TVec3f(0.0f, 0.0f, 0.0f));
    appear();
    MR::startAction(this, "HipDropDown");
    setNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown));
    MR::offBind(this);
    mItemGenerator->setTypeCoin(1);
}

bool Kuribo::tryNonActive() {
    bool isNotNearPlayer = !MR::isNearPlayerAnyTime(this, 3000.0f);
    if (isNotNearPlayer && MR::isBindedGround(this)) {
        MR::zeroVelocity(this);
        setNerve(GET_NERVE(Kuribo, KuriboNrvNonActive));
        return true;
    }

    return false;
}

bool Kuribo::tryActive() {
    if (MR::isNearPlayerAnyTime(this, 3000.0f)) {
        setNerve(GET_NERVE(Kuribo, KuriboNrvWander));
        return true;
    }

    return false;
}

bool Kuribo::tryEndBlow() {
    if (MR::isBindedGround(this) && MR::isGreaterStep(this, 10)) {
        MR::startAction(this, "Land");
        MR::onBind(this);
        setNerve(GET_NERVE(Kuribo, KuriboNrvBlowLand));
        return true;
    }

    return false;
}

bool Kuribo::tryEndBlowLand() {
    if (MR::isGreaterStep(this, 15)) {
        setNerve(GET_NERVE(Kuribo, KuriboNrvChase));
        return true;
    }

    return false;
}

bool Kuribo::tryFind() {
    if (mStateFindPlayer->isInSightPlayer()) {
#ifdef PETARI_NATIVE
        if(mNativeG2Profile)G2::check(*this,"FindPlayer before nerve");
#endif
        setNerve(GET_NERVE(Kuribo, KuriboNrvFindPlayer));
        return true;
    }

    return false;
}

bool Kuribo::tryPointBind() {
    if (isEnablePointBind() && mBindStarPointer->tryStartPointBind()) {
#ifdef PETARI_NATIVE
        if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "2P point bind before nerve/effects");
#endif
        setNerve(GET_NERVE(Kuribo, KuriboNrvBindStarPointer));
        return true;
    }

    return false;
}

bool Kuribo::tryDead() {
    if (isEnableDead()) {
        if (MR::isInDeath(this, TVec3f(0.0f, 0.0f, 0.0f)) || MR::isBindedGroundDamageFire(this) || MR::isInWater(mPosition)) {
#ifdef PETARI_NATIVE
            if(mNativeG2Profile)G2::check(*this,"source environmental kill before effects");
#endif
            if(!mNativeG2Profile)mItemGenerator->setTypeNone();
            kill();
            return true;
        }

        if (MR::isPressedRoofAndGround(this) && requestPressDown()) {
            return true;
        }
    }

    return false;
}

void Kuribo::exeWander() {
    if (std::getenv("PETARI_DIAG_KURIBO_KILL") && mNativeG2Profile && (*MR::getPlayerPos() - mPosition).length() < 700.0f) {
        std::fprintf(stderr, "[diag-kuribo] ecrase force %.0f,%.0f,%.0f\n", mPosition.x, mPosition.y, mPosition.z);
        setNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown));
        return;
    }
    MR::updateActorState(this, mStateWander);
    if (!tryFind()) {
        if (tryNonActive()) {
            return;
        }
    }
}

void Kuribo::exeFindPlayer() {
    if (!MR::updateActorStateAndNextNerve(this, mStateFindPlayer, GET_NERVE(Kuribo, KuriboNrvChase))) {
        if (mStateFindPlayer->isFindJumpBegin()) {
            if(mNativeG2Profile)G2::play(*this,"EmKuriboFind");else MR::startSoundSeVer(this, "SE_EM_KURIBO_FIND");
        }
    }
}

void Kuribo::exeChase() {
    if (MR::updateActorStateAndNextNerve(this, mStateChase, GET_NERVE(Kuribo, KuriboNrvWander))) {
        mStateWander->setWanderCenter(mPosition);
    }

    if (mStateChase->isRunning()) {
        if(mNativeG2Profile)G2::play(*this,"EmLvKuriboDash1");else MR::startLevelSoundSeVer(this, "SE_EM_LV_KURIBO_DASH1");
    }
}

void Kuribo::exeStagger() {
    if (!MR::updateActorStateAndNextNerve(this, mStateStagger, GET_NERVE(Kuribo, KuriboNrvWander))) {
        if (mStateStagger->isStaggerStart()) {
            if(mNativeG2Profile)G2::play(*this,"EmCrashS");else MR::startSoundSeVer(this, "SE_EM_CRASH_S");
            MR::startBlowHitSound(this);
        }

        if (mStateStagger->isSwooning(15)) {
            if(mNativeG2Profile)G2::play(*this,"EmLvSwoonS");else MR::startLevelSoundSeVer(this, "SE_EM_LV_SWOON_S");
        }

        if (mStateStagger->isRecoverStart()) {
            if(mNativeG2Profile)G2::play(*this,"EmKuriboSwoonRecover");else MR::startSoundSeVer(this, "SE_EM_KURIBO_SWOON_RECOVER");
        }
    }
}

void Kuribo::exeNonActive() {
    if (MR::isFirstStep(this)) {
        calcAnim();
        MR::offBind(this);
        MR::offCalcGravity(this);
        MR::offCalcShadow(this, nullptr);
    }

    MR::zeroVelocity(this);
    if (tryActive()) {
        return;
    }
}

void Kuribo::endNonActive() {
    MR::onBind(this);
    MR::onCalcGravity(this);
    MR::onCalcShadow(this, nullptr);
}

void Kuribo::exeAppearFromBox() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "AppearFromBox");
        TVec3f zDir;
        _A8.getZDir(zDir);
        MR::setVelocitySeparateHV(this, zDir, 7.0f, 30.0f);
        MR::offBind(this);
    }
    exeBlow();
}

void Kuribo::exeBlow() {
    calcPassiveMovement();
    if (MR::isStep(this, 10)) {
        MR::onBind(this);
    }

    if (tryEndBlow()) {
        return;
    }
}

void Kuribo::exeAttackSuccess() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Hit");
    }

    MR::turnDirectionToTargetUseGroundNormalDegree(this, &_B8, *MR::getPlayerPos(), 5.0f);
    calcPassiveMovement();
    if (MR::isGreaterStep(this, 60)) {
        setNerve(GET_NERVE(Kuribo, KuriboNrvWander));
    }
}

void Kuribo::exeBindStarPointer() {
    MR::updateActorStateAndNextNerve(this, mBindStarPointer, GET_NERVE(Kuribo, KuriboNrvWander));
}

void Kuribo::endBindStarPointer() {
#ifdef PETARI_NATIVE
    if(mNativeG2Profile)return; // Genuine Spine/ActorStateKeeper performs source endState.
#endif
    mBindStarPointer->kill();
}

void Kuribo::exeHipDropDown() {
    if(mNativeG2Profile){
        G2::check(*this,"source down-state");
        if(MR::isFirstStep(this)){G2::startAction(*this,G2::upsideDown(*this)?"HipDropDownReverse":"HipDropDown");G2::play(*this,"EmCrashS");MR::zeroVelocity(this);}
        if(MR::isGreaterStep(this,40)){G2::emitItem(*this,G2::ItemAction::Stomp);kill();}return;
    }

    if (MR::isFirstStep(this)) {
        MR::startSoundSeVer(this, "SE_EM_CRASH_S");
        MR::zeroVelocity(this);
    }

    if (MR::isGreaterStep(this, 40)) {
        kill();
    }
}

void Kuribo::exeFlatDown() {
    if(mNativeG2Profile){
        G2::check(*this,"source down-state");
        if(MR::isFirstStep(this)){G2::startAction(*this,G2::upsideDown(*this)?"FlatDownReverse":"FlatDown");G2::play(*this,"EmCrashS");MR::zeroVelocity(this);}
        if(MR::isGreaterStep(this,20)){G2::emitItem(*this,G2::ItemAction::Stomp);kill();}return;
    }

    if (MR::isFirstStep(this)) {
        MR::startSoundSeVer(this, "SE_EM_CRASH_S");
        MR::zeroVelocity(this);
    }

    if (MR::isGreaterStep(this, 20)) {
        kill();
    }
}

void Kuribo::exePressDown() {
    if(mNativeG2Profile)diagUnsupported(mNativeG2Profile, "crush state outside source-normal admission");
    if (MR::isFirstStep(this)) {
        MR::startSoundSeVer(this, "SE_EM_CRASH_S");
        MR::zeroVelocity(this);
    }

    if (MR::isGreaterStep(this, 180)) {
        kill();
    }
}

void Kuribo::exeBlowDown() {
    if(mNativeG2Profile){
        G2::check(*this,"source blow-down state");
        if(MR::isFirstStep(this)){G2::startAction(*this,"Blow");G2::play(*this,"EmCrashS");G2::reaction(*this);}
        calcPassiveMovement();MR::turnDirectionDegree(this,&_B8,-mVelocity,30.0f);
        if(MR::isGreaterStep(this,30)){G2::emitItem(*this,G2::ItemAction::Hit);kill();}return;
    }

    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Blow");
        MR::startSoundSeVer(this, "SE_EM_CRASH_S");
        MR::startBlowHitSound(this);
    }

    calcPassiveMovement();
    MR::turnDirectionDegree(this, &_B8, -mVelocity, 30.0f);
    if (MR::isGreaterStep(this, 30)) {
        kill();
    }
}

void Kuribo::calcPassiveMovement() {
    if (!MR::isOnGround(this)) {
        MR::addVelocityToGravity(this, 1.5f);
    }

    f32 vel;

    if (MR::isOnGround(this)) {
        vel = 0.93f;
    } else {
        vel = 0.99f;
    }

    MR::attenuateVelocity(this, vel);
    if (MR::isBindedWall(this)) {
        MR::calcReboundVelocity(&mVelocity, *MR::getWallNormal(this), 0.2f, 0.7f);
    }
}

bool Kuribo::isEnableKick() const {
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvStagger))) {
        return mStateStagger->isEnableKick();
    }

    return false;
}

bool Kuribo::isUpsideDown() const {
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvStagger))) {
        return mStateStagger->isUpsideDown();
    }

    return false;
}

bool Kuribo::isEnableDead() const {
    if(mNativeG2Profile)return G2::Detail::dead(g2State(*this));
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvWander)) || isNerve(GET_NERVE(Kuribo, KuriboNrvFindPlayer)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvChase)) || isNerve(GET_NERVE(Kuribo, KuriboNrvStagger)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvBindStarPointer)) || isNerve(GET_NERVE(Kuribo, KuriboNrvNonActive)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvAttackSuccess))) {
        return true;
    }

    return false;
}

bool Kuribo::isEnablePointBind() const {
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvWander)) || isNerve(GET_NERVE(Kuribo, KuriboNrvFindPlayer)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvChase)) || isNerve(GET_NERVE(Kuribo, KuriboNrvAttackSuccess))) {
        return true;
    }

    return false;
}

bool Kuribo::isEnableAttack() const {
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvWander)) || isNerve(GET_NERVE(Kuribo, KuriboNrvFindPlayer)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvChase))) {
        return true;
    }

    return false;
}

bool Kuribo::isEnableStamp() const {
    if(mNativeG2Profile)return G2::Detail::stamp(g2State(*this));
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvNonActive)) || isNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvPressDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvBlowDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvBlow))) {
        return false;
    }

    return true;
}

bool Kuribo::isEnablePanch() const {
    if(mNativeG2Profile)return G2::Detail::punch(g2State(*this));
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvPressDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvBlowDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvBlow))) {
        return false;
    }

    return true;
}

bool Kuribo::isEnablePushMove() const {
    if(mNativeG2Profile)return G2::Detail::push(g2State(*this));
    if (isNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvHipDropDown)) ||
        isNerve(GET_NERVE(Kuribo, KuriboNrvPressDown)) || isNerve(GET_NERVE(Kuribo, KuriboNrvBlowDown))) {
        return false;
    }

    return true;
}

void Kuribo::exeBlowLand() {
    calcPassiveMovement();
    tryEndBlowLand();
}

namespace MR {
    LiveActor* createNoItemKuriboActor(const char* pName) {
        Kuribo* kuribo = new Kuribo(pName);
        kuribo->_C5 = 0;
        return kuribo;
    }
};  // namespace MR

Kuribo::~Kuribo() {
    delete mNativeG2Profile;mNativeG2Profile=nullptr;
}
