#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/Banekiti.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class AnimScaleController;
class WalkerStateBindStarPointer;
class MapPartsRailMover;

class Banekiti : public LiveActor {
public:
    Banekiti(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void initStarPointer();
    void exeWait();
    void exeRepel();
    void exeDPDSwoon();
    void endDPDSwoon();

    /* 0x8C */ AnimScaleController* mAnimScaleCtrl;
    /* 0x90 */ WalkerStateBindStarPointer* mBindStarPointer;
    /* 0x94 */ MapPartsRailMover* mRailMover;
};
