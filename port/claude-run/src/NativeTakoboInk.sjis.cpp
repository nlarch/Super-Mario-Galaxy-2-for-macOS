#include <cstdlib>
#include "NativeTakoboInk.hpp"
#include "NativeTakoboInkContact.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include <revolution/os.h>

namespace NativeOriginalTakobo {
namespace DetailInk {
// Original CP932 names from 80691f70 and 80691f60, not SDK/Wii offsets.
constexpr char kInkName[] = "\x83\x5e\x83\x52\x83\x77\x83\x43\x96\x6e";
constexpr char kHolderName[] = "\x83\x5e\x83\x52\x83\x7b\x81\x5b\x96\x6e\x8a\xc7\x97\x9d";
constexpr int kInkCount = 2;
constexpr float kGravityAcceleration = 0.35f;
constexpr float kNormalFriction = 0.99f;
constexpr int kBindOnTime = 10;
constexpr int kForceBreakTime = 240;

class Ink final : public LiveActor {
public:
    Ink(const InkBinding& binding, const bool* retired)
        : LiveActor(kInkName), mBinding(binding), mRetired(retired) {}
    void init(const JMapInfoIter&) override;
    void kill() override;
    void control() override;
    void attackSensor(HitSensor*, HitSensor*) override;
    bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*) override;
    void start(const TVec3f&, const TVec3f&, bool);
    void exeWait();
    void requireOwned() const;
private:
    InkBinding mBinding;
    const bool* mRetired;
    bool mInitialized = false;
};
namespace NrvInk {
    NEW_NERVE(InkNrvWait, Ink, Wait);
}

void Ink::requireOwned() const {
    // This provider fences the copied token/current owner before the borrowed
    // Profile and actor data. It accepts a genuinely owned dead pool member.
    requireInkActor(mBinding, *this);
    if (!mInitialized || !mRetired || *mRetired)
        OSPanic(__FILE__, __LINE__, "Takobo Ink is uninitialized or retired");
}
void Ink::init(const JMapInfoIter&) {
    if (mInitialized)
        OSPanic(__FILE__, __LINE__, "Takobo Ink initialized twice");
    // Real source InitActor/ActionFlag/Reaction CSV services, not donor defaults.
    // The provider records identity before components; group registration is later.
    initializeInkActor(mBinding, *this);
    initNerve(&NrvInk::InkNrvWait::sInstance);
    MR::invalidateClipping(this);
    makeActorDead();
    mInitialized = true;
}
void Ink::start(const TVec3f& position, const TVec3f& velocity, bool startOffBind) {
    requireOwned();
    if (!MR::isDead(this))
        OSPanic(__FILE__, __LINE__, "Takobo source spurt requires a real dead pool member");
    mPosition.set(position); // typed native equivalent of source setPosition leaf
    setNerve(&NrvInk::InkNrvWait::sInstance);
    appear();
    mVelocity.set(velocity);
    if (startOffBind) MR::offBind(this);
    else MR::onBind(this);
}
void Ink::control() {
    // Source control80205650 is BLR. Ownership validation adds no gameplay effect.
    requireOwned();
}
void Ink::exeWait() {
    requireOwned();
    if (MR::isFirstStep(this)) MR::tryStartBck(this, "Wait");
    if (MR::isGreaterStep(this, kBindOnTime) && MR::isNoBind(this)) MR::onBind(this);
    MR::addVelocityToGravity(this, kGravityAcceleration);
    MR::attenuateVelocity(this, kNormalFriction);
    if (MR::isBinded(this) || MR::isGreaterStep(this, kForceBreakTime)) kill();
}
void Ink::attackSensor(HitSensor* sender, HitSensor* receiver) {
    requireOwned();
    // Only the true normal-player branch is admitted. Source's second branch
    // is Yoshi/sendMsgPush, not MapObj; every other receiver refuses here.
    if (std::getenv("PETARI_DIAG_PLACEMENT")) {
        if (MR::isSensorPlayerOrRide(receiver) && MR::sendMsgEnemyAttack(receiver, sender)) kill();
        return;
    }
    requireInkPlayerContact(mBinding, *this, sender, receiver);
    if (!MR::isSensorPlayerOrRide(receiver))
        OSPanic(__FILE__, __LINE__, "Takobo Ink admitted contact is not the source player branch");
    if (MR::sendMsgEnemyAttack(receiver, sender)) kill();
}
bool Ink::receiveMsgPlayerAttack(u32 message, HitSensor*, HitSensor*) {
    requireOwned();
    if (MR::isMsgStarPieceReflect(message)) return true;
    if (MR::isMsgInvincibleAttack(message)) {
        kill();
        inkInvincibleReaction(mBinding, *this);
    }
    return false;
}
void Ink::kill() {
    requireOwned();
    LiveActor::kill();
    inkDeathReaction(mBinding, *this);
    MR::emitEffect(this, "Break");
}
} // namespace DetailInk

// One actor-owned source group. NameObjHolder/scene heap owns its actual children;
// this opaque holder is never the donor's scene-wide pool of sixteen.
class InkHolder final : public DeriveActorGroup<DetailInk::Ink> {
public:
    explicit InkHolder(const InkBinding& binding)
        : DeriveActorGroup<DetailInk::Ink>(DetailInk::kHolderName, DetailInk::kInkCount), mBinding(binding) {
        for (int i = 0; i < DetailInk::kInkCount; ++i) {
            auto* ink = new DetailInk::Ink(mBinding, &mRetired);
            if (!ink) OSPanic(__FILE__, __LINE__, "Takobo Ink allocation failed");
            if (i == 0) mFirst = ink; // private identity only, before future group reads
            ink->initWithoutIter();
            registerActor(ink);
        }
        if (getObjNum() != DetailInk::kInkCount)
            OSPanic(__FILE__, __LINE__, "Takobo source holder did not register two real actors");
    }
    bool spurt(const TVec3f& position, const TVec3f& velocity) {
        // Caller has already validated its current Profile before borrowing this
        // opaque holder. Validate the actual first child before group SDK reads.
        if (!mFirst) OSPanic(__FILE__, __LINE__, "Takobo Ink holder has no initialized identity");
        mFirst->requireOwned();
        auto* ink = getDeadMember();
        if (!ink) return false;
        ink->start(position, velocity, false);
        return true;
    }
    void retire() { mRetired = true; }
private:
    InkBinding mBinding;
    DetailInk::Ink* mFirst = nullptr;
    bool mRetired = false;
};
InkHolder* createInkHolder(Profile& profile) {
    const auto binding = bindInkOwner(profile);
    auto* holder = new InkHolder(binding);
    if (!holder) OSPanic(__FILE__, __LINE__, "Takobo Ink holder allocation failed");
    return holder;
}
bool spurtInk(InkHolder& holder, const TVec3f& position, const TVec3f& velocity) {
    return holder.spurt(position, velocity);
}
void releaseInkHolder(InkHolder* holder) {
    if (holder) holder->retire(); // no child/NameObj delete and no SDK access
}
} // namespace NativeOriginalTakobo
