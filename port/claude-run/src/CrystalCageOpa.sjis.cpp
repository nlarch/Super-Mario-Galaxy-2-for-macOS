#include <cstdlib>
#include <cstdlib>
// Port de CrystalCageOpa (Galaxy 2 uniquement), d'après 0x80292EE0-0x802933A0.
// InitActor.bcsv, InitSensor.bcsv et InitCollision.bcsv remplacent MR::initActor, absent du moteur.
// Le modèle de bris remplace MR::tryCreateBreakModel, absent lui aussi. Fin de bris par kill, d'après exeBreakAfter.
// Absent de cette version : attachSupportTicoToTarget (Co-Star), image de fin de la Bva supposée à 1.
#include <cstdio>
#include <cstdlib>
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Util.hpp"

class CrystalCageOpa : public LiveActor {
public:
    CrystalCageOpa(const char* pName)
        : LiveActor(pName), mBreakModel(nullptr), mHasWaitAnim(false), mHideOnBreak(false), mObjName(nullptr), mItemType(-1), mItemCount(5) {}

    virtual void init(const JMapInfoIter& rIter) override;
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;
    virtual bool receiveMsgEnemyAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) override;

    void exeWait();
    void exeBreak();
    void exeBreakAfter();
    bool tryBreak();
    void appearItem();

    ModelObj* mBreakModel;
    bool mHasWaitAnim;
    bool mHideOnBreak;
    const char* mObjName;
    s32 mItemType;
    s32 mItemCount;
};

namespace NrvCrystalCageOpa {
    NEW_NERVE(CrystalCageOpaNrvWait, CrystalCageOpa, Wait);
    NEW_NERVE(CrystalCageOpaNrvBreak, CrystalCageOpa, Break);
    NEW_NERVE(CrystalCageOpaNrvBreakAfter, CrystalCageOpa, BreakAfter);
};  // namespace NrvCrystalCageOpa

void CrystalCageOpa::init(const JMapInfoIter& rIter) {
    MR::getObjectName(&mObjName, rIter);
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm(mObjName, nullptr, false);
    MR::connectToSceneMapObj(this);
    // InitSensor.bcsv et InitActor.bcsv diffèrent selon le modèle : le grand bloc LL a deux capteurs larges.
    const bool large = MR::isEqualString(mObjName, "CrystalCageOpaLL");
    initHitSensor(2);
    if (large) {
        MR::addHitSensorMapObj(this, "Body", 8, 310.0f, TVec3f(0.0f, 100.0f, 0.0f));
        MR::addHitSensorMapObj(this, "BodyUp", 8, 280.0f, TVec3f(0.0f, 300.0f, 0.0f));
    } else {
        MR::addHitSensorMapObj(this, "Body", 8, 0.0f, TVec3f(0.0f, 0.0f, 0.0f));
        MR::addHitSensorMapObj(this, "Hit", 8, 150.0f, TVec3f(0.0f, 150.0f, 0.0f));
    }
    MR::initCollisionParts(this, mObjName, getSensor("Body"), nullptr);
    initEffectKeeper(0, mObjName, false);
    MR::initStarPointerTarget(this, large ? 430.0f : 100.0f, TVec3f(0.0f, 0.0f, 0.0f));
    initSound(4, false);
    MR::setClippingTypeSphere(this, 300.0f);
    initNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvWait::sInstance);

    if (MR::startBvaIfExist(this, "Break")) {
        MR::setBvaFrameAndStop(this, 0.0f);
    }
    MR::useStageSwitchWriteDead(this, rIter);

    char breakName[64];
    std::snprintf(breakName, sizeof(breakName), "%sBreak", mObjName);
    mBreakModel = MR::createModelObjMapObj("クリスタル破壊モデル", breakName, getBaseMtx());
    mBreakModel->initWithoutIter();
    mBreakModel->makeActorDead();

    MR::getJMapInfoArg0NoInit(rIter, &mHasWaitAnim);
    MR::getJMapInfoArg2NoInit(rIter, &mItemType);
    MR::getJMapInfoArg3NoInit(rIter, &mItemCount);
    if (mItemType == 1) {
        MR::declareCoin(this, 1);
    } else if (mItemType != 0) {
        MR::declareStarPiece(this, mItemCount);
    }
    MR::getJMapInfoArg4NoInit(rIter, &mHideOnBreak);
    std::fprintf(stderr, "[diag-crystal] %s item=%d n=%d\n", mObjName, int(mItemType), int(mItemCount));
    appear();
}

bool CrystalCageOpa::tryBreak() {
    MR::invalidateClipping(this);
    MR::invalidateCollisionParts(this);
    MR::invalidateHitSensors(this);
    setNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvBreak::sInstance);
    return true;
}

bool CrystalCageOpa::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    std::fprintf(stderr, "[diag-crystal] %s msg=%u spin=%d dist=%.0f\n", mObjName, unsigned(msg), int(MR::isMsgPlayerSpinAttack(msg)), MR::calcDistanceToPlayer(this));
    if (!isNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvWait::sInstance)) {
        return false;
    }
    if (MR::isMsgPlayerSpinAttack(msg) || MR::isMsgJetTurtleAttack(msg)) {
        return tryBreak();
    }
    return false;
}

bool CrystalCageOpa::receiveMsgEnemyAttack(u32, HitSensor*, HitSensor*) {
    if (!isNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvWait::sInstance)) {
        return false;
    }
    return tryBreak();
}

void CrystalCageOpa::exeWait() {
    if (std::getenv("PETARI_DIAG_TICO_CAGE") && __fabsf(mPosition.x + 25890.0f) < 200.0f && __fabsf(mPosition.z + 20340.0f) < 200.0f && MR::isNearPlayer(this, 1500.0f)) { std::fprintf(stderr, "[diag-tico] cage brisee\n"); setNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvBreak::sInstance); return; }
    static const bool autoTestOn = std::getenv("PETARI_DIAG_CRISTAL") != nullptr;
    if (autoTestOn && getNerveStep() % 120 == 119 && mPosition.distance(*MR::getPlayerPos()) < 700.0f) {
        const bool done = receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("Body"), getSensor("Hit"));
        std::fprintf(stderr, "[diag-crystal] auto coup, accepte=%d\n", int(done));
    }
    if (MR::isFirstStep(this) && mHasWaitAnim) {
        MR::tryStartAllAnim(this, "Wait");
    }
    static const bool autoTest = std::getenv("PETARI_DIAG_CRYSTAL_AUTO") != nullptr;
    if (autoTest && MR::isGreaterStep(this, 60) && MR::calcDistanceToPlayer(this) < 900.0f) tryBreak();
}

void CrystalCageOpa::exeBreak() {
    if (MR::isFirstStep(this)) {
        mBreakModel->appear();
        MR::startAction(mBreakModel, "Break");
        MR::startSound(this, MR::isEqualString(mObjName, "CrystalCageOpaLL") ? "SE_OJ_CRYSTL_CAGE_L_NT_BREAK" : "SE_OJ_CRYSTL_CAGE_NT_BREAK");
        if (!mHideOnBreak && MR::isExistBva(this, "Break")) {
            MR::setBvaFrameAndStop(this, 1.0f);
        } else {
            MR::hideModel(this);
        }
        appearItem();
        if (MR::isValidSwitchDead(this)) {
            MR::onSwitchDead(this);
        }
        std::fprintf(stderr, "[diag-crystal] casse\n");
    }
    if (!MR::isEqualString(mObjName, "CrystalCageOpaLarge") && MR::isStep(this, 2)) {
        MR::stopScene(3);
    }
    if (MR::isActionEnd(mBreakModel)) {
        setNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvBreakAfter::sInstance);
    }
}

void CrystalCageOpa::exeBreakAfter() {
    if (MR::isFirstStep(this)) {
        mBreakModel->kill();
        MR::validateClipping(this);
    }
}

void CrystalCageOpa::appearItem() {
    if (mItemType == 0) {
        return;
    }
    if (mItemType == 1) {
        MR::appearCoinPop(this, mPosition, 1);
        return;
    }
    const bool ok = MR::appearStarPiece(this, mPosition, mItemCount, 10.0f, 40.0f, false);
    std::fprintf(stderr, "[diag-crystal] star bits n=%d ok=%d pos=%.0f,%.0f,%.0f\n", int(mItemCount), int(ok), mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagCrystalCageOpa(const char* pName) {
    return new CrystalCageOpa(pName);
}
