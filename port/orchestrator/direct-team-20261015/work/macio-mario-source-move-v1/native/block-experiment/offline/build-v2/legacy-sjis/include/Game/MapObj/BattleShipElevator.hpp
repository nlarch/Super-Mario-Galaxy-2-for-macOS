#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/BattleShipElevator.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class BattleShipElevator : public MapObjActor {
public:
    BattleShipElevator(const char*);

    virtual ~BattleShipElevator();
    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeWait();
    void exeMove();
    void exeEnd();
};
