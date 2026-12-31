#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossKameckVs1.hpp"
#pragma once

#include "Game/Boss/BossKameckSequencer.hpp"

class BossKameckStateBattle;

class BossKameckVs1 : public BossKameckSequencer {
public:
    BossKameckVs1();

    virtual void start();
    virtual void init(BossKameck*, const JMapInfoIter&);
    virtual void attackSensor(HitSensor*, HitSensor*);
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);

    void exeOpeningDemo();
    void exeBattleLv1();
    void exeBattleLv2();
    void exePowerUpDemo();
    void exeBattleLv3();
    void exeEndDemo();
    bool isBattle() const;

    /* 0x14 */ BossKameckStateBattle* mStateBattle;
};
