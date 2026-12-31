#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/TerritoryMover.hpp"
#pragma once

#include <JSystem/JGeometry.hpp>
#include <revolution.h>

class LiveActor;

class TerritoryMover {
public:
    TerritoryMover(f32);

    void decideNextTargetPos(const LiveActor*);
    bool isReachedTarget(const LiveActor*, f32);

    void setCenter(const TVec3f& rPos) NO_INLINE {
        mCenter.set(rPos);
    }

    /* 0x00 */ f32 mRadius;
    /* 0x04 */ TVec3f mCenter;
    /* 0x10 */ TVec3f mTarget;
};
