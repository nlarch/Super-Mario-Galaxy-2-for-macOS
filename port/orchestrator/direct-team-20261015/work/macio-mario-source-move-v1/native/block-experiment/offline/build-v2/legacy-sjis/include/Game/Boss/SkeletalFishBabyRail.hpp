#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/SkeletalFishBabyRail.hpp"
#pragma once

#include "Game/LiveActor//LiveActor.hpp"

class SkeletalFishBabyRailHolder;

class SkeletalFishBabyRail : public LiveActor {
public:
    SkeletalFishBabyRail(const char*);

    virtual ~SkeletalFishBabyRail();
    virtual void init(const JMapInfoIter&);

    s32 _8C;
};