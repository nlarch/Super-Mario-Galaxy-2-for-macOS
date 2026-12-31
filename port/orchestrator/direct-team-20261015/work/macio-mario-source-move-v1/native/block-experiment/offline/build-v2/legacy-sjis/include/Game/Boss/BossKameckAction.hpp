#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossKameckAction.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class BossKameck;
class HitSensor;

class BossKameckAction : public ActorStateBase< BossKameck > {
public:
    BossKameckAction(const char*, BossKameck*);

    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    }

    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
        return false;
    }

    virtual bool receiveMsgEnemyAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
        return false;
    }

    virtual bool receiveMsgPush(HitSensor*, HitSensor*) {
        return false;
    }

    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
        return false;
    }
};
