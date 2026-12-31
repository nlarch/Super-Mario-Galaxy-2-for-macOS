#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunBattleVs1Lv1.hpp"
#pragma once

#include "Game/Boss/DinoPackunAction.hpp"

class DinoPackunStateDamage;

class DinoPackunBattleVs1Lv1 : public DinoPackunAction {
public:
    DinoPackunBattleVs1Lv1(DinoPackun*);

    virtual ~DinoPackunBattleVs1Lv1();
    virtual void appear();
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    bool tryFind();

    void exeStart();
    void exeTurn();
    void exeWalk();
    void exeFind();
    void exeChase();
    void exeCoolDown();
    void exeAttackHit();
    void exeDamage();

    /* 0x14 */ DinoPackunStateDamage* mStateDamage;
};
