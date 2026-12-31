// Port de WireCoverCage, d'apres 0x8032A790. Objet fixe avec collision. arg0 : collision WireCoverCageDrill.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class WireCoverCage : public LiveActor {
public:
    WireCoverCage(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void WireCoverCage::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("WireCoverCage", nullptr, false);
    MR::connectToSceneCollisionMapObj(this);
    initHitSensor(1);
    MR::addHitSensorMapObj(this, "Body", 8, 300.0f, TVec3f(0.0f, 0.0f, 0.0f));
    s32 drill = -1;
    MR::getJMapInfoArg0NoInit(rIter, &drill);
    MR::initCollisionParts(this, drill > 0 ? "WireCoverCageDrill" : "WireCoverCage", getSensor("Body"), nullptr);
    MR::setClippingTypeSphere(this, 2000.0f);
    makeActorAppeared();
    std::fprintf(stderr, "[diag-obj] WireCoverCage %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagWireCoverCage(const char* pName) {
    return new WireCoverCage(pName);
}
