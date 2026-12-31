// Port de CoinAppearSpot, d'apres 0x8028DE30-0x8028DF70.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/MapObj/CoinHolder.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"

class CoinAppearSpot : public LiveActor {
public:
    CoinAppearSpot(const char* pName) : LiveActor(pName), mCoinNum(8) { mMtx.identity(); }
    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual MtxPtr getBaseMtx() const { return const_cast<TPos3f&>(mMtx).toMtxPtr(); }
    TPos3f mMtx;
    s32 mCoinNum;
};

void CoinAppearSpot::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    MR::makeMtxTR(mMtx.toMtxPtr(), this);
    MR::connectToSceneMapObjMovement(this);
    MR::setGroupClipping(this, rIter, 8);
    MR::setClippingTypeSphere(this, 100.0f);
    MR::getJMapInfoArg0NoInit(rIter, &mCoinNum);
    MR::declareCoin(this, mCoinNum);
    // Equivalent G1 de useStageSwitchSyncAppear.
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] CoinAppearSpot %.0f %.0f %.0f pieces %d\n", mPosition.x, mPosition.y, mPosition.z, mCoinNum);
}

void CoinAppearSpot::appear() {
    LiveActor::appear();
    MR::appearCoinPop(this, mPosition, mCoinNum);
}

NameObj* createDiagCoinAppearSpot(const char* pName) {
    return new CoinAppearSpot(pName);
}
