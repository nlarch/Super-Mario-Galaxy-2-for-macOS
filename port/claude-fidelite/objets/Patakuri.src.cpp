// Port de Patakuri et de PatakuriWing (Galaxy 2 uniquement), d'après 0x801E4960-0x801E5A00 et 0x801E5B10.
// Kuribo.arc fournit le modèle et les animations ; InitActorPatakuri.bcsv remplace MR::initActor, absent du moteur :
//   DefaultPos, Executor EnemyDecoration, Model Kuribo, Light Strong, Rail Need, Effect Kuribo, Binder 70/30,
//   StarPointer 100, Sound 4, Clipping 300. InitSensorPatakuri : Body (Enemy, 75), attack (EnemyAttack, 55).
//   InitSwitchPatakuri : SW_DEAD écriture auto, SW_AWAKE lecture.
// Un Kuribo intérieur (nom SJIS « クリボー », 0xD0 octets) apparaît quand le Patakuri tombe.
// Neuf nerfs, dans l'ordre du DOL (r13-0x44c8 ...) : Wait, Blow, SwoonLand, StaggerEnd, HipDropDown, HipDropEnd,
//   Eaten, SupportFreeze, Dead. Les noms Blow/HipDropEnd/Eaten/Dead sont déduits des animations et des appels.
// Écarts connus : Yoshi (YoshiLockOnTarget, tryYoshiEat, messages de langue) absent ; événement fn_80376D50 (drapeau de
//   jeu 0x35) absent ; sons absents ; générateur d'objets : seule la pièce de piétinement du DOL (appearCoinPop) est émise.
#include <cstdio>
#include <cstdlib>
#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/Enemy/Kuribo.hpp"
#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/PartsModel.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Util.hpp"

class PatakuriWing : public PartsModel {
public:
    PatakuriWing(LiveActor* pHost);

    void exeWait() {}
    void exeDamage();
    void damage();

    bool mFlagA;
    bool mFlagB;
};

namespace NrvPatakuriWing {
    NEW_NERVE(PatakuriWingNrvWait, PatakuriWing, Wait);
    NEW_NERVE(PatakuriWingNrvDamage, PatakuriWing, Damage);
};  // namespace NrvPatakuriWing

PatakuriWing::PatakuriWing(LiveActor* pHost)
    : PartsModel(pHost, "\x89H", "PatakuriWing", nullptr, -1, false), mFlagA(false), mFlagB(false) {
    initFixedPosition(TVec3f(0.0f, 0.0f, 0.0f), TVec3f(0.0f, 90.0f, 0.0f), "Head");
    initWithoutIter();
    initNerve(&NrvPatakuriWing::PatakuriWingNrvWait::sInstance);
}

void PatakuriWing::damage() {
    MR::startAction(this, "Damage");
    mFlagA = false;
    mFlagB = true;
    setNerve(&NrvPatakuriWing::PatakuriWingNrvDamage::sInstance);
}

void PatakuriWing::exeDamage() {
    if (MR::isBckStopped(this)) {
        kill();
    }
}

class Patakuri : public LiveActor {
public:
    Patakuri(const char* pName)
        : LiveActor(pName), mKuribo(nullptr), mQuat(0.0f, 0.0f, 0.0f, 1.0f), mFront(0.0f, 0.0f, 0.0f), mWing(nullptr), mScaleController(nullptr),
          mBindStarPointer(nullptr) {}

    virtual void init(const JMapInfoIter& rIter) override;
    virtual void control() override;
    virtual void calcAndSetBaseMtx() override;
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver) override;
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;

    void exeWait();
    void exeBlow();
    void exeSwoonLand();
    void exeStaggerEnd();
    void exeHipDropDown();
    void exeHipDropEnd();
    void exeEaten();
    void exeSupportFreeze();
    void exeDead();

    bool isWaitOrFreeze() const;
    bool tryTrample();
    bool tryHipDrop();
    void calcKuriboPos(TVec3f* pDst) const;
    void releaseKuribo();

    Kuribo* mKuribo;              // 0x90
    TQuat4f mQuat;                // 0x94
    TVec3f mFront;                // 0xA4
    PatakuriWing* mWing;          // 0xB0
    AnimScaleController* mScaleController;  // 0xB4
    WalkerStateBindStarPointer* mBindStarPointer;  // 0xB8
};

namespace NrvPatakuri {
    NEW_NERVE(PatakuriNrvWait, Patakuri, Wait);
    NEW_NERVE(PatakuriNrvBlow, Patakuri, Blow);
    NEW_NERVE(PatakuriNrvSwoonLand, Patakuri, SwoonLand);
    NEW_NERVE(PatakuriNrvStaggerEnd, Patakuri, StaggerEnd);
    NEW_NERVE(PatakuriNrvHipDropDown, Patakuri, HipDropDown);
    NEW_NERVE(PatakuriNrvHipDropEnd, Patakuri, HipDropEnd);
    NEW_NERVE(PatakuriNrvEaten, Patakuri, Eaten);
    NEW_NERVE(PatakuriNrvSupportFreeze, Patakuri, SupportFreeze);
    NEW_NERVE(PatakuriNrvDead, Patakuri, Dead);
};  // namespace NrvPatakuri

#define PATA_NRV(n) GET_NERVE(Patakuri, PatakuriNrv##n)

void Patakuri::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("Kuribo", nullptr, false);
    MR::connectToSceneEnemyDecoration(this);
    MR::initLightCtrl(this);
    initRailRider(rIter);
    initEffectKeeper(1, "Kuribo", false);
    initBinder(70.0f, 30.0f, 0);
    MR::initStarPointerTarget(this, 100.0f, TVec3f(0.0f, 0.0f, 0.0f));
    initSound(4, false);
    MR::setClippingTypeSphere(this, 300.0f);
    initHitSensor(2);
    MR::addHitSensorEnemy(this, "Body", 8, 75.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorEnemyAttack(this, "attack", 8, 55.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::useStageSwitchWriteDead(this, rIter);
    MR::initShadowVolumeSphere(this, 60.0f);

    MR::moveCoordAndTransToNearestRailPos(this);
    MR::makeQuatAndFrontFromRotate(&mQuat, &mFront, this);
    MR::onCalcGravity(this);

    mKuribo = new Kuribo("\x83N\x83\x8a\x83{\x81[");
    mKuribo->mPosition.set(mPosition);
    mKuribo->initWithoutIter();
    MR::setClippingTypeSphere(mKuribo, 1000.0f);
    mKuribo->makeActorDead();
    if (MR::isValidInfo(rIter)) {
        MR::setGroupClipping(this, rIter, 32);
        MR::setGroupClipping(mKuribo, rIter, 32);
    }

    mWing = new PatakuriWing(this);
    MR::startAction(mWing, "Wait");
    MR::startAction(this, "PatakuriWait");

    initNerve(PATA_NRV(Wait));
    mScaleController = new AnimScaleController(nullptr);
    mBindStarPointer = new WalkerStateBindStarPointer(this, mScaleController);
    std::fprintf(stderr, "[diag-pataku] init %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
    makeActorAppeared();
}

void Patakuri::control() {
    mScaleController->updateNerve();
    TVec3f up(-mGravity.x, -mGravity.y, -mGravity.z);
    MR::blendQuatUpFront(&mQuat, up, mFront, 0.05f, 0.2f);
    if (isNerve(PATA_NRV(Wait)) && mBindStarPointer->tryStartPointBind()) {
        setNerve(PATA_NRV(SupportFreeze));
    }
}

void Patakuri::calcAndSetBaseMtx() {
    MR::setBaseTRMtx(this, mQuat);
    TVec3f scale = mScaleController->_C * mScale;
    MR::setBaseScale(this, scale);
}

void Patakuri::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (!MR::isSensorPlayer(pReceiver)) {
        MR::sendMsgPushAndKillVelocityToTarget(this, pReceiver, pSender);
        return;
    }
    if (MR::isSensorEnemyAttack(pSender) && isNerve(PATA_NRV(Wait))) {
        if (!MarioAccess::isHipDropFalling() && MR::sendMsgEnemyAttack(pReceiver, pSender)) {
            MR::startAction(this, "PatakuriHit");
            MR::startAction(mWing, "Hit");
        } else {
            MR::sendMsgPush(pReceiver, pSender);
        }
    }
}

bool Patakuri::isWaitOrFreeze() const {
    return isNerve(PATA_NRV(Wait)) || isNerve(PATA_NRV(SupportFreeze));
}

// 0x801E4F40 : aligne le corps du Kuribo intérieur sur le corps du Patakuri.
void Patakuri::calcKuriboPos(TVec3f* pDst) const {
    TVec3f kuriboRoot, kuriboBody, selfRoot, selfBody;
    MR::extractMtxTrans(MR::getJointMtx(mKuribo, "Root"), &kuriboRoot);
    MR::extractMtxTrans(MR::getJointMtx(mKuribo, "Body"), &kuriboBody);
    MR::extractMtxTrans(MR::getJointMtx(this, "Root"), &selfRoot);
    MR::extractMtxTrans(MR::getJointMtx(this, "Body"), &selfBody);
    pDst->set(mPosition.x - (kuriboBody.x - kuriboRoot.x) + (selfBody.x - selfRoot.x),
              mPosition.y - (kuriboBody.y - kuriboRoot.y) + (selfBody.y - selfRoot.y),
              mPosition.z - (kuriboBody.z - kuriboRoot.z) + (selfBody.z - selfRoot.z));
}

// 0x801E4E50 : piétinement.
bool Patakuri::tryTrample() {
    if (!isWaitOrFreeze()) {
        return false;
    }
    mWing->damage();
    setNerve(PATA_NRV(Dead));
    TVec3f pos;
    calcKuriboPos(&pos);
    mKuribo->appearHipDropped(pos, mQuat);
    std::fprintf(stderr, "[diag-pataku] pietine\n");
    return true;
}

// 0x801E4ED0 : coup de cul.
bool Patakuri::tryHipDrop() {
    if (!isWaitOrFreeze()) {
        return false;
    }
    MR::offBind(this);
    MR::zeroVelocity(this);
    MR::invalidateHitSensors(this);
    mWing->damage();
    setNerve(PATA_NRV(HipDropDown));
    std::fprintf(stderr, "[diag-pataku] coup de cul\n");
    return true;
}

bool Patakuri::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgLockOnStarPieceShoot(msg)) {
        return true;
    }
    if (MR::isMsgPlayerTrample(msg)) {
        return tryTrample();
    }
    if (MR::isMsgPlayerHipDrop(msg)) {
        return tryHipDrop();
    }
    if (MR::isMsgPlayerHitAll(msg) || MR::isMsgStarPieceAttack(msg)) {
        mWing->damage();
        setNerve(PATA_NRV(Dead));
        TVec3f pos;
        calcKuriboPos(&pos);
        mKuribo->appearBlowed(pos, mQuat, mVelocity);
        mKuribo->receiveMsgPlayerAttack(msg, pSender, pReceiver);
        MR::invalidateClipping(mKuribo);
        MR::invalidateClipping(this);
        std::fprintf(stderr, "[diag-pataku] souffle\n");
        return true;
    }
    return false;
}

// Messages de Yoshi (langue, relâché, annulé) : absents de cette version.
bool Patakuri::receiveOtherMsg(u32, HitSensor*, HitSensor*) {
    return false;
}

// 0x801E52A0 : vol sur le rail, ralentit aux deux bouts, se tourne vers Mario si le rail est vertical.
void Patakuri::exeWait() {
    // Essai sans manette : PETARI_DIAG_OBJ_AUTO envoie un vrai message après 400 images (piétinement, coup de cul, coup de poing).
    static const bool autoTestOn = std::getenv("PETARI_DIAG_OBJ_AUTO") != nullptr;
    static s32 autoCount = 0;
    if (autoTestOn && getNerveStep() == 400) {
        const u32 messages[] = {ACTMES_PLAYER_TRAMPLE, ACTMES_PLAYER_HIP_DROP, ACTMES_PLAYER_PUNCH};
        const u32 msg = messages[autoCount++ % 3];
        const bool done = receiveMsgPlayerAttack(msg, getSensor("Body"), getSensor("Body"));
        std::fprintf(stderr, "[diag-pataku] auto message %u, accepte=%d pos=%.0f,%.0f,%.0f\n", unsigned(msg), int(done), mPosition.x, mPosition.y, mPosition.z);
    }
    if (MR::isBckOneTimeAndStopped(this)) {
        MR::startAction(mWing, "Wait");
        MR::startAction(this, "PatakuriWait");
    }
    f32 speed = 1.0f;
    f32 total = MR::getRailTotalLength(this);
    f32 coord = MR::getRailCoord(this) - 30.0f;
    if (total - coord < 200.0f) {
        coord = (total - 30.0f) - coord;
    }
    if (coord < 200.0f) {
        speed = MR::getInterpolateValue(MR::normalize(coord, 0.0f, 200.0f), 0.2f, 1.0f);
    }
    const TVec3f& dir = MR::getRailDirection(this);
    TVec3f yAxis(0, 1, 0);
    if (!MR::isSameDirection(dir, mGravity, 0.1f)) {
        if (100.0f <= MR::getRailCoord(this) - 30.0f) {
            MR::turnVecToVecDegree(&mFront, mFront, dir, 3.0f, yAxis);
        } else {
            TVec3f back(-dir.x, -dir.y, -dir.z);
            MR::turnVecToVecDegree(&mFront, mFront, back, 3.0f, yAxis);
        }
    } else {
        TVec3f toPlayer(MR::getPlayerPos()->x - mPosition.x, MR::getPlayerPos()->y - mPosition.y, MR::getPlayerPos()->z - mPosition.z);
        MR::normalize(&toPlayer);
        MR::turnVecToVecDegree(&mFront, mFront, toPlayer, 2.0f, yAxis);
    }
    MR::moveCoordAndFollowTrans(this, 4.0f * speed);
    if (MR::isRailReachedNearGoal(this, 30.0f)) {
        MR::reverseRailDirection(this);
    }
}

void Patakuri::exeBlow() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Blow");
    }
    MR::applyVelocityDampAndGravity(this, 0.3f, 0.8f, 0.96f, 0.93f, 1.0f);
    if (MR::isOnGround(this)) {
        setNerve(PATA_NRV(SwoonLand));
    }
}

void Patakuri::exeSwoonLand() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "SwoonLand");
    }
    if (MR::isActionEnd(this)) {
        setNerve(PATA_NRV(StaggerEnd));
    }
}

void Patakuri::exeStaggerEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "StaggerEnd");
    }
    if (MR::isActionEnd(this)) {
        setNerve(PATA_NRV(Dead));
        TVec3f pos, zero(0.0f, 0.0f, 0.0f);
        calcKuriboPos(&pos);
        mKuribo->appearBlowed(pos, mQuat, zero);
    }
}

void Patakuri::releaseKuribo() {
    setNerve(PATA_NRV(Dead));
    TVec3f pos;
    calcKuriboPos(&pos);
    mKuribo->mPosition.set(pos);
    MR::appearCoinPop(mKuribo, mKuribo->mPosition, 1);
    mKuribo->calcAndSetBaseMtx();
    mKuribo->kill();
}

void Patakuri::exeHipDropDown() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "HipDropDown");
    }
    mPosition.set(*MR::getPlayerPos());
    if (!MR::isActionEnd(this)) {
        if (MarioAccess::isHipDropLand()) {
            setNerve(PATA_NRV(HipDropEnd));
        }
    } else {
        releaseKuribo();
    }
}

void Patakuri::exeHipDropEnd() {
    if (MR::isActionEnd(this)) {
        releaseKuribo();
    }
}

void Patakuri::exeEaten() {
    if (MR::isStep(this, 1)) {
        mWing->mFlagB = true;
        MR::hideModelAndOnCalcAnim(this);
    }
}

void Patakuri::exeSupportFreeze() {
    MR::updateActorStateAndNextNerve(this, mBindStarPointer, PATA_NRV(Wait));
}

void Patakuri::exeDead() {
    if (MR::isFirstStep(this)) {
        MR::invalidateHitSensors(this);
    }
    if (MR::isStep(this, 1)) {
        MR::hideModel(this);
    }
    if (MR::isDead(mWing) && MR::isDead(mKuribo)) {
        kill();
    }
}

NameObj* createDiagPatakuri(const char* pName) {
    return new Patakuri(pName);
}
