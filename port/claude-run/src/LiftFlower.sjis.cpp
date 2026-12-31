class LiveActor;
void AudG2ActionRegister(const LiveActor*, const char*);
void AudG2ActionTick(LiveActor*);
bool AudG2ActionSound(const LiveActor*, const char*);
// Port de LiftFlower (Galaxy 2 uniquement), d'après 0x802C3830-0x802C40C0.
// Absent de cette version : le cadre LiftFlowerFrame, l'ombre et les sons.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/Util/SoundUtil.hpp"

class LiftFlower : public LiveActor {
public:
    LiftFlower(const char* pName) : LiveActor(pName), mBase(0.0f, 0.0f, 0.0f), mHeight(600.0f), mWait(0) {}
    virtual void init(const JMapInfoIter& rIter);
    void place(f32 rate);
    bool stepWait(s32 duration);
    void exeWaitStart();
    void exeWait();
    void exeMoveUp();
    void exeTop();
    void exeSign();
    void exeDisappear();
    void exeHidden();
    void exeAppear();
    TVec3f mBase;
    f32 mHeight;
    s32 mWait;
    TPos3f mFrameMtx;
};

namespace NrvLiftFlower {
    NEW_NERVE(LiftFlowerNrvWaitStart, LiftFlower, WaitStart);
    NEW_NERVE(LiftFlowerNrvWait, LiftFlower, Wait);
    NEW_NERVE(LiftFlowerNrvMoveUp, LiftFlower, MoveUp);
    NEW_NERVE(LiftFlowerNrvTop, LiftFlower, Top);
    NEW_NERVE(LiftFlowerNrvSign, LiftFlower, Sign);
    NEW_NERVE(LiftFlowerNrvDisappear, LiftFlower, Disappear);
    NEW_NERVE(LiftFlowerNrvHidden, LiftFlower, Hidden);
    NEW_NERVE(LiftFlowerNrvAppear, LiftFlower, Appear);
}

void LiftFlower::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("LiftFlower", nullptr, false);
    MR::connectToSceneCollisionMapObj(this);
    initSound(4, false);
    initHitSensor(1);
    // InitSensor.bcsv : Body, MapObj, rayon 300. InitCollision.bcsv : articulation ColPos.
    MR::addHitSensorMapObj(this, "Body", 8, 300.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::initCollisionParts(this, "LiftFlower", getSensor("Body"), MR::getJointMtx(this, "ColPos"));
    mBase.set(mPosition);
    s32 height = -1;
    MR::getJMapInfoArg0NoInit(rIter, &height);
    if (height >= 0) mHeight = static_cast<f32>(height);
    MR::getJMapInfoArg1NoInit(rIter, &mWait);
    if (mWait < 0) mWait = 0;
    MR::setClippingTypeSphere(this, 300.0f); // InitActor.bcsv
    MR::setClippingFar100m(this);
    mFrameMtx.setInline(getBaseMtx());
    MR::createModelObjMapObj("LiftFlowerFrame", "LiftFlowerFrame", mFrameMtx.toMtxPtr())->makeActorAppeared();
    MR::initShadowFromCSV(this, "Shadow");
    MR::excludeCalcShadowToMyCollision(this, nullptr);
    std::fprintf(stderr, "[diag-obj] LiftFlower %.0f %.0f %.0f h=%.0f\n", mPosition.x, mPosition.y, mPosition.z, mHeight);
    initNerve(GET_NERVE(LiftFlower, LiftFlowerNrvWaitStart));
    MR::calcGravity(this);
    makeActorAppeared();
}

void LiftFlower::place(f32 rate) {
    TVec3f up;
    MR::calcUpVec(&up, this);
    mPosition.set(mBase.x + up.x * mHeight * rate, mBase.y + up.y * mHeight * rate, mBase.z + up.z * mHeight * rate);
}

bool LiftFlower::stepWait(s32 duration) {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Wait");
        MR::validateClipping(this);
    }
    place(0.0f);
    return MR::isGreaterStep(this, duration + 60);
}

void LiftFlower::exeWaitStart() {
    if (stepWait(0)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvMoveUp));
}

void LiftFlower::exeWait() {
    if (stepWait(mWait)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvMoveUp));
}

void LiftFlower::exeMoveUp() {
    if (MR::isFirstStep(this)) fprintf(stderr, "[diag-lift] monte %.0f %.0f %.0f h=%.0f\n", mBase.x, mBase.y, mBase.z, mHeight);
    const s32 steps = static_cast<s32>(mHeight / 10.0f);
    AudG2ActionSound(this, "MoveUp");
    place(MR::calcNerveEaseOutRate(this, steps));
    if (MR::isGreaterStep(this, steps)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvTop));
}

void LiftFlower::exeTop() {
    if (MR::isFirstStep(this)) fprintf(stderr, "[diag-lift] haut %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
    if (MR::isFirstStep(this)) AudG2ActionSound(this, "MoveStop");
    place(1.0f);
    if (MR::isGreaterStep(this, 30)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvSign));
}

void LiftFlower::exeSign() {
    if (MR::isFirstStep(this)) MR::startAction(this, "DisappearSign");
    if (MR::isStep(this, 10) || MR::isStep(this, 38) || MR::isStep(this, 66)) AudG2ActionSound(this, "DisappearSign");
    place(1.0f);
    if (MR::isBrkStopped(this)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvDisappear));
}

void LiftFlower::exeDisappear() {
    if (MR::isFirstStep(this)) MR::startAction(this, "Disappear");
    if (MR::isActionEnd(this)) {
        setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvHidden));
        MR::invalidateCollisionParts(this);
    }
}

void LiftFlower::exeHidden() {
    if (MR::isFirstStep(this)) MR::hideModel(this);
    if (MR::isGreaterStep(this, 45)) {
        mPosition.set(mBase);
        setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvAppear));
    }
}

void LiftFlower::exeAppear() {
    if (MR::isFirstStep(this)) {
        MR::showModel(this);
        MR::startAction(this, "Appear");
        MR::startSound(this, "SE_OJ_LIFT_FLOWER_EXPAND");
    }
    if (MR::isStep(this, 1)) MR::validateCollisionParts(this);
    if (MR::isActionEnd(this)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvWait));
}

NameObj* createDiagLiftFlower(const char* pName) {
    return new LiftFlower(pName);
}
