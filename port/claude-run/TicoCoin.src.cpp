// Port de TicoCoin, d'apres 0x80322D20-0x803231D0.
// Absents : ombre, etat Appear sur interrupteur, sauvegarde de la piece (isCollectedInStage), score.
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class TicoCoin : public LiveActor {
public:
    TicoCoin(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);
    void exeRotate();
    void exeCollect();
    void exeDisappear();
};

namespace NrvTicoCoin {
    NEW_NERVE(TicoCoinNrvRotate, TicoCoin, Rotate);
    NEW_NERVE(TicoCoinNrvCollect, TicoCoin, Collect);
    NEW_NERVE(TicoCoinNrvDisappear, TicoCoin, Disappear);
}

void TicoCoin::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("TicoCoin", nullptr, false);
    MR::connectToSceneNoSilhouettedMapObj(this);       // InitActor.bcsv : MapObjNoSilhouetted
    initHitSensor(1);
    MR::addHitSensorMapObj(this, "Body", 4, 120.0f, TVec3f(0.0f, 0.0f, 0.0f));   // InitSensor.bcsv
    MR::setClippingTypeSphere(this, 300.0f);
    initSound(4, false);
    MR::calcGravity(this);
    initNerve(GET_NERVE(TicoCoin, TicoCoinNrvRotate));
    MR::startBva(this, "Normal");
    makeActorAppeared();
    std::fprintf(stderr, "[diag-obj] TicoCoin %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

bool TicoCoin::receiveOtherMsg(u32 msg, HitSensor*, HitSensor*) {
    if (!MR::isMsgItemGet(msg) || !isNerve(GET_NERVE(TicoCoin, TicoCoinNrvRotate))) return false;
    setNerve(GET_NERVE(TicoCoin, TicoCoinNrvCollect));
    return true;
}

void TicoCoin::exeRotate() {
    if (MR::isFirstStep(this)) MR::startAction(this, "Rotate");
}

void TicoCoin::exeCollect() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Get");
        MR::hideModel(this);
        std::fprintf(stderr, "[diag-obj] TicoCoin prise\n");
    }
    if (MR::isGreaterStep(this, 2)) {
        kill();
        setNerve(GET_NERVE(TicoCoin, TicoCoinNrvDisappear));
    }
}

void TicoCoin::exeDisappear() {}

NameObj* createDiagTicoCoin(const char* pName) {
    return new TicoCoin(pName);
}
