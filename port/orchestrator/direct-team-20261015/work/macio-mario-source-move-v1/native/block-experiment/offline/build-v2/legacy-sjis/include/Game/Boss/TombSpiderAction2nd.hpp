#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderAction2nd.hpp"
#pragma once

#include "Game/Boss/TombSpiderActionBase.hpp"

class TombSpider;
class HitSensor;

class TombSpiderAction2nd : public TombSpiderActionBase {
public:
    TombSpiderAction2nd(TombSpider*);

    virtual void init();
    virtual void appear();
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeWait();
    void exeAttackStart();
    void exeAttackLoop();
    void exeAttackEnd();
    void exeDamageEye();
    void exeDamageHip();
    void exeDamageGland();
    void exeSwoon();
    void exeChanceStart();
    void exeChanceWait();
    void exeChanceDamage();
    void exeChanceDamageLast();
    void exeChanceEnd();
    void exeWaitDemo();
};
