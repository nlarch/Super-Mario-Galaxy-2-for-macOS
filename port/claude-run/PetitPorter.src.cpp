// Port de PetitPorter et PetitPorterWarpPoint, d'apres 0x802D8690-0x802D9760.
// Trajet d'apres 0x802D8D10-0x802D92E0 : animations de Mario PetitPorterStart / PetitPorterEnd, Mario cache pendant le saut,
// musique BGM_SMG2_EV_PORTER pendant le minuteur, retour au porteur. Ecarts restants : pas de cameras multi-acteurs ni de rush
// (Mario n'est pas lie au porteur), pas de sons d'action (WarpStart, MarioDisappear, TimerStart, TimerNearlyUp, TimerEnd),
// pas d'adjustPorterBGGM ni de reprise de la musique d'avant, pas de launchRescuedStrayTico. Pas de capteur Binder, pas de rotation de joint, pas de PetitPorterMediator :
// le lien entre porteur et arrivee se fait par arg0 dans une table locale.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/GamePadUtil.hpp"
#include <cstdio>
#include <cstdlib>

namespace {
    struct WarpEntry { s32 id; TVec3f pos; };
    WarpEntry sWarp[8];
    s32 sWarpNum = 0;
    const TVec3f* findWarp(s32 id) {
        for (s32 i = 0; i < sWarpNum; i++) if (sWarp[i].id == id) return &sWarp[i].pos;
        return nullptr;
    }
}

class PetitPorterWarpPoint : public LiveActor {
public:
    PetitPorterWarpPoint(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void PetitPorterWarpPoint::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    s32 id = -1;
    MR::getJMapInfoArg0NoInit(rIter, &id);
    if (sWarpNum < 8) {
        sWarp[sWarpNum].id = id;
        sWarp[sWarpNum].pos.set(mPosition);
        sWarpNum++;
    }
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] PetitPorterWarpPoint %d %.0f %.0f %.0f\n", id, mPosition.x, mPosition.y, mPosition.z);
}

class PetitPorter : public LiveActor {
public:
    PetitPorter(const char* pName) : LiveActor(pName), mId(-1), mTime(1200) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeWait();
    void exeWaitActive();
    void exeStart();
    void exeArrive();
    void exeAway();
    void exeReturnStart();
    void exeReturnEnd();
    s32 mId;
    s32 mTime;
    TVec3f mReturn;
    TVec3f mWarp;
};

namespace NrvPetitPorter {
    NEW_NERVE(PetitPorterNrvWait, PetitPorter, Wait);
    NEW_NERVE(PetitPorterNrvWaitActive, PetitPorter, WaitActive);
    NEW_NERVE(PetitPorterNrvStart, PetitPorter, Start);
    NEW_NERVE(PetitPorterNrvArrive, PetitPorter, Arrive);
    NEW_NERVE(PetitPorterNrvAway, PetitPorter, Away);
    NEW_NERVE(PetitPorterNrvReturnStart, PetitPorter, ReturnStart);
    NEW_NERVE(PetitPorterNrvReturnEnd, PetitPorter, ReturnEnd);
}

void PetitPorter::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("PetitPorter", nullptr, false);
    MR::connectToSceneCollisionMapObj(this);       // InitActor.bcsv : MapObj
    initHitSensor(1);
    MR::addHitSensorMapObj(this, "Body", 8, 120.0f, TVec3f(0.0f, 0.0f, 0.0f));   // InitSensor.bcsv
    MR::initCollisionParts(this, "PetitPorter", getSensor("Body"), nullptr);     // InitCollision.bcsv
    MR::setClippingTypeSphere(this, 800.0f);
    initSound(4, false);
    MR::getJMapInfoArg0NoInit(rIter, &mId);
    MR::getJMapInfoArg1NoInit(rIter, &mTime);
    MR::useStageSwitchWriteA(this, rIter);
    MR::useStageSwitchWriteB(this, rIter);
    initNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    else if (MR::isValidSwitchA(this)) MR::onSwitchA(this);
    makeActorAppeared();
    std::fprintf(stderr, "[diag-obj] PetitPorter %d %.0f %.0f %.0f temps %d\n", mId, mPosition.x, mPosition.y, mPosition.z, mTime);
}

void PetitPorter::exeWait() {
    if (MR::isFirstStep(this)) MR::startAction(this, "Wait");
    if (MR::isActorOnPlayer(this)) setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWaitActive));
}

void PetitPorter::exeWaitActive() {
    if (MR::isFirstStep(this)) MR::startAction(this, "WaitActive");
    if (!MR::isActorOnPlayer(this)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
    } else if (MR::isPadSwing(0) || (std::getenv("PETARI_DIAG_PORTER") != nullptr && MR::isGreaterStep(this, 60))) {
        const TVec3f* warp = findWarp(mId);
        if (warp == nullptr) {
            std::fprintf(stderr, "[diag-obj] PetitPorter sans arrivee %d\n", mId);
            setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
            return;
        }
        if (MR::isValidSwitchB(this)) MR::onSwitchB(this);
        MR::startAction(this, "Spin");
        MR::invalidateClipping(this);
        mReturn.set(*MR::getPlayerPos());
        mWarp.set(*warp);
        std::fprintf(stderr, "[diag-obj] PetitPorter depart vers %.0f %.0f %.0f\n", warp->x, warp->y, warp->z);
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvStart));
    }
}

// 0x802D8D10 : Mario joue PetitPorterStart, la musique s'arrete ; 0x802D8E80 : Mario cache au point d'arrivee.
void PetitPorter::exeStart() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));
        MR::stopStageBGM(0);
    }
    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {
        MR::hidePlayer();
        MR::setPlayerPos(mWarp);
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvArrive));
    }
}

// 0x802D8F30 : Mario reparait avec PetitPorterEnd, musique du porteur, puis le minuteur demarre.
void PetitPorter::exeArrive() {
    if (MR::isFirstStep(this)) {
        MR::showPlayer();
        MR::startBckPlayer("PetitPorterEnd", static_cast<const char*>(nullptr));
        MR::startStageBGM("BGM_SMG2_EV_PORTER", false);
        std::fprintf(stderr, "[diag-obj] PetitPorter arrivee\n");
    }
    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));
    }
}

// 0x802D9020 : minuteur ; a la fin, l'interrupteur B retombe et le retour commence.
void PetitPorter::exeAway() {
    if (MR::isPlayerDead()) return;
    if (MR::isGreaterEqualStep(this, mTime - 1)) {
        if (MR::isValidSwitchB(this)) MR::offSwitchB(this);
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvReturnStart));
    }
}

// 0x802D9120 puis 0x802D91E0 : Mario repart avec PetitPorterStart et revient au porteur.
void PetitPorter::exeReturnStart() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));
        MR::stopStageBGM(0);
    }
    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {
        MR::hidePlayer();
        MR::setPlayerPos(mReturn);
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvReturnEnd));
    }
}

// 0x802D92E0 : Mario reparait avec PetitPorterEnd, le porteur joue Return, l'interrupteur A retombe.
void PetitPorter::exeReturnEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Return");
        MR::showPlayer();
        MR::startBckPlayer("PetitPorterEnd", static_cast<const char*>(nullptr));
    }
    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {
        if (MR::isValidSwitchA(this)) MR::offSwitchA(this);
        MR::validateClipping(this);
        MR::invalidateHitSensors(this);
        std::fprintf(stderr, "[diag-obj] PetitPorter retour\n");
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
    }
}

NameObj* createDiagPetitPorter(const char* pName) {
    return new PetitPorter(pName);
}

NameObj* createDiagPetitPorterWarpPoint(const char* pName) {
    return new PetitPorterWarpPoint(pName);
}
