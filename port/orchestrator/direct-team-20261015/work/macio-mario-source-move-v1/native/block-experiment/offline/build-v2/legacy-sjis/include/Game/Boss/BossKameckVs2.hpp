#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossKameckVs2.hpp"
#pragma once

#include "Game/Boss/BossKameckSequencer.hpp"

class BossKameckBarrier;
class BossKameckStateBattle;

class BossKameckVs2 : public BossKameckSequencer {
public:
    BossKameckVs2();

    virtual void start();
    virtual void init(BossKameck*, const JMapInfoIter&);
    virtual void attackSensor(HitSensor*, HitSensor*);
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);

    void exeOpeningDemo();
    void exeBattleLv1();
    void exeBattleLv2();
    void exePowerUpDemo();
    void exeBattleLv3();
    void exeBattleLv4();
    void exeEndDemo();
    bool isBattle() const;

    /* 0x14 */ BossKameckStateBattle* mStateBattle;
    /* 0x18 */ BossKameckBarrier* mBarrier;
};
