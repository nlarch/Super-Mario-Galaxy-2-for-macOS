class LiveActor;
void AudG2ActionRegister(const LiveActor*, const char*);
void AudG2ActionTick(LiveActor*);
bool AudG2ActionSound(const LiveActor*, const char*);
// Port de StarPieceCluster (Galaxy 2 uniquement), d'après 0x80314E80-0x803150E0.
// InitActor.bcsv, InitSensor.bcsv et InitSwitch.bcsv de l'archive remplacent MR::initActor, absent du moteur.
// Absents de cette version : objet enfant (aucun ChildObjInfo dans ce niveau) et son d'action.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SceneUtil.hpp"

class StarPieceCluster : public LiveActor {
public:
    StarPieceCluster(const char* pName) : LiveActor(pName) {}

    virtual void init(const JMapInfoIter& rIter) override;
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver) override;

    void exeWait() {}
    void exeBreak();
};

namespace NrvStarPieceCluster {
    NEW_NERVE(StarPieceClusterNrvWait, StarPieceCluster, Wait);
    NEW_NERVE(StarPieceClusterNrvBreak, StarPieceCluster, Break);
};  // namespace NrvStarPieceCluster

void StarPieceCluster::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("StarPieceCluster", nullptr, false);
    MR::connectToSceneMapObj(this);
    initHitSensor(1);
    MR::addHitSensorEnemyAttack(this, "Body", 8, 500.0f, TVec3f(0.0f, 0.0f, 0.0f));
    initEffectKeeper(0, "StarPieceCluster", false);
    initSound(4, false);
    MR::setClippingTypeSphere(this, 300.0f);
    MR::needStageSwitchWriteA(this, rIter);
    std::fprintf(stderr, "[diag-cluster] enfants=%d\n", int(MR::getChildObjNum(rIter)));
    initNerve(&NrvStarPieceCluster::StarPieceClusterNrvWait::sInstance);
    appear();
}

void StarPieceCluster::exeBreak() {
    if (MR::isFirstStep(this)) {
        MR::shakeCameraStrong();
        MR::tryRumblePadVeryStrong(this, 0);
        AudG2ActionSound(this, "Break");
        if (MR::isRegisteredEffect(this, "Break")) {
            MR::emitEffect(this, "Break");
        }
        MR::onSwitchA(this);
        std::fprintf(stderr, "[diag-cluster] casse\n");
    }
    kill();
}

void StarPieceCluster::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isSensorPlayerOrRide(pReceiver)) {
        setNerve(&NrvStarPieceCluster::StarPieceClusterNrvBreak::sInstance);
    }
}

NameObj* createDiagStarPieceCluster(const char* pName) {
    return new StarPieceCluster(pName);
}
