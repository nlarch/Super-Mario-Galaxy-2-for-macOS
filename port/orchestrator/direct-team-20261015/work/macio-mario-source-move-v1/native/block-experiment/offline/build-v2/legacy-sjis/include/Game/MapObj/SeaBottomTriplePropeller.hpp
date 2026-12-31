#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SeaBottomTriplePropeller.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class AudSeKeeper;
class CollisionParts;

class SeaBottomTriplePropeller : public LiveActor {
public:
    SeaBottomTriplePropeller(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void calcAnim();
    virtual void control();

    void exeWait();
    void exeBreak();

    /* 0x8C */ CollisionParts* mPropellerCollision[3];
    /* 0x98 */ AudSeKeeper* mAudSeKeeper;
};
