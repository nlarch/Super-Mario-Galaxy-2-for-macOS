#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SpinLeverSwitch.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MapObjConnector;

class SpinLeverSwitch : public LiveActor {
public:
    SpinLeverSwitch(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void calcAndSetBaseMtx();
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeWait();
    void exeSwitchOn();
    void exeEnd();

    /* 0x8C */ MapObjConnector* mConnector;
};
