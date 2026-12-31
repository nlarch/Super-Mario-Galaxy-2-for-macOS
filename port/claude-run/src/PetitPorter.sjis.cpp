class LiveActor;
bool AudG2ActionSound(const LiveActor*, const char*);
#include "Game/Camera/CameraTargetArg.hpp"
#include "Game/Camera/CameraTargetMtx.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
namespace MR { unsigned int g2StageBgmId(); void g2RestartStageBgm(unsigned int); }
static unsigned int sG2PorterBgm = 0;
#include <cmath>
#include "Game/Util/JointController.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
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
    // PetitPorterMediator (0x802D9800, 0x802D98E0) lie porteur et point d'arrivee par arg0 ; ici une table locale.
    // Le point garde sa matrice makeMtxTR (0x802D9610), cible de la liaison a l'arrivee.
    struct WarpEntry { s32 id; TVec3f pos; TPos3f mtx; };
    WarpEntry sWarp[8];
    s32 sWarpNum = 0;
    const WarpEntry* findWarp(s32 id) {
        for (s32 i = 0; i < sWarpNum; i++) if (sWarp[i].id == id) return &sWarp[i];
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
        MR::makeMtxTR(sWarp[sWarpNum].mtx.toMtxPtr(), this);
        sWarpNum++;
    }
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] PetitPorterWarpPoint %d %.0f %.0f %.0f\n", id, mPosition.x, mPosition.y, mPosition.z);
}

namespace {
    // Cameras du placement (0x806A7930-0x806A7974) et cible (0x806A7918), en Shift-JIS.
    const char cCamBaseIn[] = "\212\356\223\137\202\305\203\217\201\133\203\166\203\103\203\223";
    const char cCamWarpOut[] = "\203\217\201\133\203\166\223\137\202\305\203\217\201\133\203\166\203\101\203\105\203\147";
    const char cCamWarpIn[] = "\203\217\201\133\203\166\223\137\202\305\203\217\201\133\203\166\203\103\203\223";
    const char cCamBaseOut[] = "\212\356\223\137\202\305\203\217\201\133\203\166\203\101\203\105\203\147";
    const char cCamTarget[] = "\203\112\203\201\203\211\203\136\201\133\203\121\203\142\203\147\203\137\203\176\201\133";
}

// Etats d'apres les 11 nerfs de __sinit (0x802D9CA0) : Wait et WaitActive partagent 0x802D8AD0, Done n'execute rien (0x802D9DD0).
class PetitPorter : public LiveActor {
public:
    PetitPorter(const char* pName) : LiveActor(pName), mId(-1), mTime(1200) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual void calcAndSetBaseMtx();
    virtual void updateHitSensor(HitSensor* pSensor);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);
    void exeWait();
    void exeStart();
    void exeWarpOut();
    void exeArrive();
    void exeAway();
    void exeReturnStart();
    void exeReturnWarp();
    void exeReturnEnd();
    void exeDone() {}
    bool calcJointGear(TPos3f* pMtx, const JointControllerInfo& rInfo);
    void startCamera(const char* pName);
    void endCameras(const char* pFirst, const char* pSecond);
    s32 mId;                                   // +0xC4 (point d'arrivee, ici par arg0)
    s32 mTime;                                 // +0xC8
    f32 mGearAngle = 0.0f;                     // +0xCC
    f32 mGearSpeed = 0.0f;                     // +0xD0
    LiveActor* mBindActor = nullptr;           // +0xD4
    TPos3f mBindMtx;                           // +0xD8 : matrice imposee a Mario pendant la liaison
    TPos3f mRushMtx;                           // +0x108 : matrice de Mario au debut de l'elan
    TPos3f mBaseTR;                            // +0x90
    const WarpEntry* mWarp = nullptr;
    ActorCameraInfo* mCameraInfo = nullptr;    // +0x138
    CameraTargetMtx* mCameraTarget = nullptr;  // +0x13C
    JointControlDelegator<PetitPorter>* mGear = nullptr;  // +0x140
};

namespace NrvPetitPorter {
    NEW_NERVE(PetitPorterNrvWaitActive, PetitPorter, Wait);
    NEW_NERVE(PetitPorterNrvWait, PetitPorter, Wait);
    NEW_NERVE(PetitPorterNrvStart, PetitPorter, Start);
    NEW_NERVE(PetitPorterNrvWarpOut, PetitPorter, WarpOut);
    NEW_NERVE(PetitPorterNrvArrive, PetitPorter, Arrive);
    NEW_NERVE(PetitPorterNrvAway, PetitPorter, Away);
    NEW_NERVE(PetitPorterNrvReturnStart, PetitPorter, ReturnStart);
    NEW_NERVE(PetitPorterNrvReturnWarp, PetitPorter, ReturnWarp);
    NEW_NERVE(PetitPorterNrvReturnEnd, PetitPorter, ReturnEnd);
    NEW_NERVE(PetitPorterNrvDone, PetitPorter, Done);
}

// 0x802D8720. InitSensor.bcsv : Body 120 et Binder 500 a rappel (il suit Mario, 0x802D93C0).
void PetitPorter::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("PetitPorter", nullptr, false);
    MR::connectToSceneCollisionMapObj(this);       // InitActor.bcsv : MapObj
    initHitSensor(2);
    MR::addHitSensorMapObj(this, "Body", 8, 120.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorCallbackBinder(this, "Binder", 8, 500.0f);
    MR::initCollisionParts(this, "PetitPorter", getSensor("Body"), nullptr);     // InitCollision.bcsv
    MR::setClippingTypeSphere(this, 800.0f);
    initSound(4, false);
    MR::getJMapInfoArg0NoInit(rIter, &mId);
    MR::getJMapInfoArg1NoInit(rIter, &mTime);
    MR::makeMtxTR(mBaseTR.toMtxPtr(), this);
    mBindMtx = mBaseTR;
    initNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
    mCameraTarget = new CameraTargetMtx(cCamTarget);
    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamBaseIn);
    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamWarpOut);
    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamWarpIn);
    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamBaseOut);
    mGear = MR::createJointDelegatorWithNullChildFunc(this, &PetitPorter::calcJointGear, "Gear");
    MR::useStageSwitchWriteA(this, rIter);
    MR::useStageSwitchWriteB(this, rIter);
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    else if (MR::isValidSwitchA(this)) MR::onSwitchA(this);
    makeActorAppeared();
    MR::invalidateHitSensor(this, "Binder");
    std::fprintf(stderr, "[diag-obj] PetitPorter %d %.0f %.0f %.0f temps %d\n", mId, mPosition.x, mPosition.y, mPosition.z, mTime);
}

// 0x802D8990
void PetitPorter::calcAndSetBaseMtx() {
    mGear->registerCallBack();
    LiveActor::calcAndSetBaseMtx();
}

// 0x802D89D0 : rotation de l'engrenage autour de Y.
bool PetitPorter::calcJointGear(TPos3f* pMtx, const JointControllerInfo&) {
    TPos3f rot;
    rot.identity();
    MR::makeMtxRotate(rot.toMtxPtr(), TVec3f(0.0f, mGearAngle, 0.0f));
    pMtx->concat(*pMtx, rot);
    return true;
}

// 0x802D93C0 : le capteur Binder suit Mario, l'elan part des qu'il est valide.
void PetitPorter::updateHitSensor(HitSensor* pSensor) {
    MR::setSensorPos(pSensor, *MR::getPlayerPos());
}

// 0x802D9400 : l'elan de Mario lie Mario au porteur ; ensuite le porteur impose sa matrice a chaque image.
bool PetitPorter::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgAutoRushBegin(msg) && mBindActor == nullptr) {
        mBindActor = MR::getSensorHost(pSender);
        mBindMtx.setInline(mBindActor->getBaseMtx());
        mRushMtx = mBindMtx;
        MR::invalidateHitSensor(this, "Binder");
        const bool depart = isNerve(GET_NERVE(PetitPorter, PetitPorterNrvWaitActive)) || isNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
        std::fprintf(stderr, "[diag-obj] PetitPorter elan %s, Mario lie au porteur\n", depart ? "aller" : "retour");
        if (depart) setNerve(GET_NERVE(PetitPorter, PetitPorterNrvStart));
        else setNerve(GET_NERVE(PetitPorter, PetitPorterNrvReturnStart));
        return true;
    }
    if (MR::isMsgUpdateBaseMtx(msg)) {
        MR::setPlayerBaseMtx(mBindMtx.toMtxPtr());
        return true;
    }
    return false;
}

// Cible de camera sur la matrice de liaison, comme la copie de +0xD8 vers +0x13C du DOL.
void PetitPorter::startCamera(const char* pName) {
    if (mCameraInfo == nullptr || mCameraTarget == nullptr) return;
    mCameraTarget->setMtx(mBindMtx.toMtxPtr());
    MR::startMultiActorCameraTargetOther(this, mCameraInfo, pName, CameraTargetArg(mCameraTarget), -1);
}

void PetitPorter::endCameras(const char* pFirst, const char* pSecond) {
    if (mCameraInfo == nullptr) return;
    MR::endMultiActorCamera(this, mCameraInfo, pFirst, true, -1);
    MR::endMultiActorCamera(this, mCameraInfo, pSecond, true, -1);
}

// 0x802D8AD0 : Wait et WaitActive. L'engrenage accelere sous Mario (+0.2 jusqu'a 3.6), ralentit sinon (jusqu'a 1.2).
// Depart : toupie sur le porteur, Spin, capteur Binder valide ; l'elan de Mario fait le reste (receiveOtherMsg).
// Ecart : le DOL lit un octet de Mario (fn_803B4E10, +0x704) ; ici la secousse isPadSwing(0). Pas de lacher d'objet porte.
void PetitPorter::exeWait() {
    const bool active = isNerve(GET_NERVE(PetitPorter, PetitPorterNrvWaitActive));
    if (active) mGearSpeed = mGearSpeed + 0.2f < 3.6f ? mGearSpeed + 0.2f : 3.6f;
    else mGearSpeed = mGearSpeed - 0.2f > 1.2f ? mGearSpeed - 0.2f : 1.2f;
    mGearAngle = std::fmod(360.0f + (mGearAngle + mGearSpeed), 360.0f);
    if (MR::isFirstStep(this)) {
        MR::startAction(this, active ? "WaitActive" : "Wait");
        MR::validateHitSensor(this, "Body");
        MR::invalidateHitSensor(this, "Binder");
    }
    AudG2ActionSound(this, "Rotate");
    static const bool diag = std::getenv("PETARI_DIAG_PORTER") != nullptr;
    const bool spin = MR::isPadSwing(0) || (diag && MR::isStep(this, 61));
    if (active && spin && MR::isActorOnPlayer(this)) {
        mWarp = findWarp(mId);
        if (mWarp == nullptr) {
            std::fprintf(stderr, "[diag-obj] PetitPorter sans arrivee %d\n", mId);
            return;
        }
        if (MR::isValidSwitchB(this)) MR::onSwitchB(this);
        MR::startAction(this, "Spin");
        MR::invalidateClipping(this);
        MR::validateHitSensor(this, "Binder");
        std::fprintf(stderr, "[diag-obj] PetitPorter depart vers %.0f %.0f %.0f\n", mWarp->pos.x, mWarp->pos.y, mWarp->pos.z);
    } else if (!active && MR::isActorOnPlayer(this)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWaitActive));
    } else if (active && !MR::isActorOnPlayer(this)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWait));
    }
}

// 0x802D8D10 : Mario lie glisse en 20 images de sa place a 50 au-dessus du porteur, joue PetitPorterStart, disparait.
void PetitPorter::exeStart() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));
        startCamera(cCamBaseIn);
        AudG2ActionSound(this, "WarpStart");
        sG2PorterBgm = MR::g2StageBgmId();
        MR::stopStageBGM(0);
    }
    const f32 rate = MR::calcNerveRate(this, 20) < 1.0f ? MR::calcNerveRate(this, 20) : 1.0f;
    TPos3f goal = mBaseTR;
    MR::addTransMtxLocalY(goal.toMtxPtr(), 50.0f);
    MR::blendMtx(mRushMtx.toMtxPtr(), goal.toMtxPtr(), rate, mBindMtx.toMtxPtr());
    if (MR::isStep(this, 30)) AudG2ActionSound(this, "MarioDisappear");
    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvWarpOut));
    }
}

// 0x802D8E80 : la liaison passe sur le point d'arrivee, Mario cache, jusqu'a la fin d'interpolation de la camera.
// Garde : 120 images si la camera ne s'interpole pas (absente du fichier de cameras).
void PetitPorter::exeWarpOut() {
    if (MR::isFirstStep(this)) {
        mBindMtx = mWarp->mtx;
        startCamera(cCamWarpOut);
        MR::hidePlayer();
    }
    if (MR::isCameraInterpolatingNearlyEnd() || MR::isGreaterStep(this, 120)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvArrive));
    }
}

// 0x802D8F30 : Mario reparait avec PetitPorterEnd, musique du porteur ; a la fin, liaison rompue et minuteur.
void PetitPorter::exeArrive() {
    if (MR::isFirstStep(this)) {
        MR::showPlayer();
        MR::startBckPlayer("PetitPorterEnd", static_cast<const char*>(nullptr));
        MR::startStageBGM("BGM_SMG2_EV_PORTER", false);
        std::fprintf(stderr, "[diag-obj] PetitPorter arrivee\n");
    }
    if (MR::isStep(this, 25)) AudG2ActionSound(this, "TimerStart");
    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {
        endCameras(cCamBaseIn, cCamWarpOut);
        mBindActor = nullptr;
        MR::endBindAndPlayerWait(this);
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));
    }
}

// 0x802D9020 : minuteur ; a la fin, l'interrupteur B retombe et le capteur Binder rappelle Mario (elan de retour).
void PetitPorter::exeAway() {
    if (MR::isFirstStep(this)) MR::invalidateHitSensors(this);
    if (MR::isPlayerDead()) return;
    AudG2ActionSound(this, "TimerLv");
    if (MR::isStep(this, mTime - 51)) AudG2ActionSound(this, "TimerNearlyUp");
    if (MR::isStep(this, mTime - 1)) AudG2ActionSound(this, "TimerEnd");
    if (MR::isGreaterEqualStep(this, mTime - 1)) {
        if (MR::isValidSwitchB(this)) MR::offSwitchB(this);
        MR::validateHitSensor(this, "Binder");
    }
}

// 0x802D9120 : Mario lie sur place joue PetitPorterStart et disparait.
void PetitPorter::exeReturnStart() {
    if (MR::isFirstStep(this)) {
        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));
        startCamera(cCamWarpIn);
        MR::stopStageBGM(0);
    }
    if (MR::isStep(this, 30)) AudG2ActionSound(this, "MarioDisappear");
    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvReturnWarp));
    }
}

// 0x802D91E0 : pas de PetitPorterExitPoint dans ce niveau, donc retour a 50 au-dessus du porteur ; musique d'avant reprise.
void PetitPorter::exeReturnWarp() {
    if (MR::isFirstStep(this)) {
        mBindMtx = mBaseTR;
        MR::addTransMtxLocalY(mBindMtx.toMtxPtr(), 50.0f);
        startCamera(cCamBaseOut);
        if (sG2PorterBgm != 0) {
            std::fprintf(stderr, "[audio-bgm] PetitPorter reprise 0x%08x\n", sG2PorterBgm);
            MR::g2RestartStageBgm(sG2PorterBgm);
            sG2PorterBgm = 0;
        }
        MR::hidePlayer();
    }
    if (MR::isCameraInterpolatingNearlyEnd() || MR::isGreaterStep(this, 120)) {
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvReturnEnd));
    }
}

// 0x802D92E0 : Mario reparait avec PetitPorterEnd, le porteur joue Return ; le porteur reste ensuite inerte (Done).
void PetitPorter::exeReturnEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Return");
        MR::showPlayer();
        MR::startBckPlayer("PetitPorterEnd", static_cast<const char*>(nullptr));
    }
    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {
        if (MR::isValidSwitchA(this)) MR::offSwitchA(this);
        endCameras(cCamWarpIn, cCamBaseOut);
        mBindActor = nullptr;
        MR::endBindAndPlayerWait(this);
        MR::validateClipping(this);
        MR::invalidateHitSensors(this);
        std::fprintf(stderr, "[diag-obj] PetitPorter retour\n");
        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvDone));
    }
}

NameObj* createDiagPetitPorter(const char* pName) {
    return new PetitPorter(pName);
}

NameObj* createDiagPetitPorterWarpPoint(const char* pName) {
    return new PetitPorterWarpPoint(pName);
}
