class LiveActor;
bool AudG2ActionSound(const LiveActor*, const char*);
// Port de RestartObj (Galaxy 2 uniquement), d'après 0x802F1700-0x802F2120.
// ActorInfo/*.bcsv de RestartObj.arc remplacent MR::initActor, absent du moteur :
//   InitActor : DefaultPos, Executor MapObjNoSilhouetted, Model RestartObj, Light Strong, Effect RestartObj,
//     StarPointer rayon 70 décalage (0,200,0), Sound 4, Clipping 1000. InitSensor : Body 100 / Spin 400 / Shake 40 (MapObj, 8).
//     InitSwitch : SW_A et SW_AWAKE en lecture.
// Le numéro de reprise est celui du moteur : MR::getPlayerRestartIdInfo / setPlayerRestartIdInfo (JMapIdInfo).
// Écarts connus. Absents : Yoshi (YoshiLockOnTarget, langue), Co-Star Tico
//   (attachSupportTicoToTarget, isMsgPlayerSpinAttackOrSupportTico), manette Wii (isPadMode), Luigi, sons, ombre,
//   collectTicoCoinIfSaved.
#include <cstdio>
#include <cstdlib>
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/MapObj/MapObjConnector.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Util.hpp"
#include "Game/Util/JMapIdInfo.hpp"
#include "Game/Util/SystemUtil.hpp"

class RestartObj : public LiveActor {
public:
    RestartObj(const char* pName) : LiveActor(pName), mRestartId(-1, -1), mConnector(nullptr) {}

    virtual void init(const JMapInfoIter& rIter) override;
    virtual void initAfterPlacement() override;
    virtual void calcAndSetBaseMtx() override;
    virtual void updateHitSensor(HitSensor* pSensor) override;
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver) override;
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;

    void exeWait();
    void exeCollect();
    void exeCollectAfter();
    void exeShake();
    void exeAfter();
    void changeTexture(bool collected);
    bool isSwitchBlocked() const;

    JMapIdInfo mRestartId;
    MapObjConnector* mConnector;
};

namespace NrvRestartObj {
    NEW_NERVE(RestartObjNrvWait, RestartObj, Wait);
    NEW_NERVE(RestartObjNrvCollect, RestartObj, Collect);
    NEW_NERVE(RestartObjNrvCollectAfter, RestartObj, CollectAfter);
    NEW_NERVE(RestartObjNrvShake, RestartObj, Shake);
    NEW_NERVE(RestartObjNrvAfter, RestartObj, After);
};  // namespace NrvRestartObj

void RestartObj::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("RestartObj", nullptr, false);
    MR::connectToSceneMapObj(this);
    MR::initLightCtrl(this);
    initEffectKeeper(0, "RestartObj", false);
    initHitSensor(3);
    MR::addHitSensorMapObj(this, "Body", 8, 100.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorCallbackMapObj(this, "Spin", 8, 400.0f);
    MR::addHitSensorMapObj(this, "Shake", 8, 40.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::initStarPointerTarget(this, 70.0f, TVec3f(0.0f, 200.0f, 0.0f));
    initSound(4, false);
    MR::setClippingTypeSphere(this, 1000.0f);
    MR::useStageSwitchReadA(this, rIter);

    s32 number = -1;
    MR::getJMapInfoArg0NoInit(rIter, &number);
    mRestartId.initialize(number, rIter);
    mConnector = new MapObjConnector(this);

    const bool collected = mRestartId == *MR::getPlayerRestartIdInfo();
    changeTexture(collected);
    if (!collected) {
        initNerve(GET_NERVE(RestartObj, RestartObjNrvWait));
    } else {
        initNerve(GET_NERVE(RestartObj, RestartObjNrvCollectAfter));
    }
    std::fprintf(stderr, "[diag-restart] init zone=%d no=%d dejaPris=%d\n", int(mRestartId.mZoneID), int(mRestartId._0), int(collected));
    makeActorAppeared();
}

void RestartObj::initAfterPlacement() {
    mConnector->attachToUnder();
}

void RestartObj::calcAndSetBaseMtx() {
    LiveActor::calcAndSetBaseMtx();
    mConnector->connect();
    TVec3f up;
    MR::calcUpVec(&up, this);
    mGravity.set(-up.x, -up.y, -up.z);
}

// 0x802F1B30 : le capteur « Spin » suit le point du mât (400 unités vers le haut) le plus proche du joueur.
void RestartObj::updateHitSensor(HitSensor* pSensor) {
    TVec3f up;
    MR::calcUpVec(&up, this);
    TVec3f top(mPosition.x + up.x * 400.0f, mPosition.y + up.y * 400.0f, mPosition.z + up.z * 400.0f);
    TVec3f foot;
    MR::calcPerpendicFootToLineInside(&foot, *MR::getPlayerPos(), mPosition, top);
    pSensor->mPosition.set(foot);
}

bool RestartObj::isSwitchBlocked() const {
    return isNerve(GET_NERVE(RestartObj, RestartObjNrvWait)) && MR::isValidSwitchA(this) && !MR::isOnSwitchA(this);
}

void RestartObj::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (MarioAccess::isInRush() || MR::isPlayerElementModeHopper()) {
        if (MR::isSensorPlayerOrRide(pReceiver) && pSender == getSensor("Body") &&
            isNerve(GET_NERVE(RestartObj, RestartObjNrvWait)) && !isNerve(GET_NERVE(RestartObj, RestartObjNrvCollect))) {
            setNerve(GET_NERVE(RestartObj, RestartObjNrvCollect));
        }
        return;
    }
    if (pSender == getSensor("Shake")) {
        if (isNerve(GET_NERVE(RestartObj, RestartObjNrvAfter))) {
            setNerve(GET_NERVE(RestartObj, RestartObjNrvAfter));
        } else if (isNerve(GET_NERVE(RestartObj, RestartObjNrvCollectAfter))) {
            setNerve(GET_NERVE(RestartObj, RestartObjNrvShake));
        }
    }
}

bool RestartObj::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (isSwitchBlocked()) {
        return false;
    }
    if (pReceiver != getSensor("Spin")) {
        return false;
    }
    if (isNerve(GET_NERVE(RestartObj, RestartObjNrvCollect)) || isNerve(GET_NERVE(RestartObj, RestartObjNrvShake))) {
        return false;
    }
    if (!MR::isMsgPlayerSpinAttack(msg)) {
        return false;
    }
    if (isNerve(GET_NERVE(RestartObj, RestartObjNrvWait))) {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvCollect));
    } else {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvShake));
    }
    return true;
}

bool RestartObj::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (!MR::isSensorPlayerOrRide(pSender) || !isNerve(GET_NERVE(RestartObj, RestartObjNrvWait))) {
        return false;
    }
    if (isSwitchBlocked()) {
        return false;
    }
    if (pReceiver == getSensor("Body") && MR::isMsgPlayerKick(msg)) {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvCollect));
        return true;
    }
    return false;
}

void RestartObj::exeWait() {
    // Essai sans manette : PETARI_DIAG_OBJ_AUTO envoie le vrai message de rotation sur le capteur « Spin » après 300 images.
    static const bool autoTestOn = std::getenv("PETARI_DIAG_OBJ_AUTO") != nullptr;
    if (autoTestOn && getNerveStep() == 300) {
        const bool done = receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("Body"), getSensor("Spin"));
        std::fprintf(stderr, "[diag-restart] auto rotation, accepte=%d\n", int(done));
    }
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Before");
        if (MR::isRegisteredEffect(this, "Light")) {
            MR::emitEffect(this, "Light");
        }
    }
}

void RestartObj::exeCollect() {
    if (MR::isFirstStep(this)) {
        MR::tryRumblePadMiddle(this, 0);
        MR::setPlayerRestartIdInfo(mRestartId);
        std::fprintf(stderr, "[diag-restart] pris zone=%d no=%d\n", int(mRestartId.mZoneID), int(mRestartId._0));
        MR::startAction(this, "Get");
        changeTexture(true);
    }
    if (MR::isActionEnd(this)) {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvCollectAfter));
    }
}

void RestartObj::exeCollectAfter() {
    static const bool autoTestOn = std::getenv("PETARI_DIAG_OBJ_AUTO") != nullptr;
    if (autoTestOn && getNerveStep() == 300) {
        const bool done = receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("Body"), getSensor("Spin"));
        std::fprintf(stderr, "[diag-restart] auto secousse, accepte=%d\n", int(done));
    }
    if (MR::isFirstStep(this)) {
        MR::tryStartAction(this, "After");
    }
}

void RestartObj::exeShake() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Shake");
        AudG2ActionSound(this, "Shake");
        MR::tryRumblePadWeak(this, 0);
    }
    if (MR::isActionEnd(this)) {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvAfter));
    }
}

void RestartObj::exeAfter() {
    if (MR::isFirstStep(this)) {
        MR::tryStartAction(this, "After");
    }
    if (MR::isStep(this, 5)) {
        setNerve(GET_NERVE(RestartObj, RestartObjNrvCollectAfter));
    }
}

void RestartObj::changeTexture(bool collected) {
    MR::startBtpAndSetFrameAndStop(this, "Change", collected ? 1.0f : 0.0f);
}

NameObj* createDiagRestartObj(const char* pName) {
    return new RestartObj(pName);
}
