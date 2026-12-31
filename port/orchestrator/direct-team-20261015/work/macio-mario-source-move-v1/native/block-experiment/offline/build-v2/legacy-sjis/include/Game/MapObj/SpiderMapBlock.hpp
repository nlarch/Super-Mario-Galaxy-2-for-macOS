#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SpiderMapBlock.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class SpiderMapBlock : public LiveActor {
public:
    SpiderMapBlock(const char*);

    virtual ~SpiderMapBlock();
    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);
    virtual bool receiveMsgEnemyAttack(u32, HitSensor*, HitSensor*);

    /* 0x8C */ f32 mPosZ;
};
