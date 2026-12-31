#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TripodBossStepSequence.hpp"
#pragma once

#include <revolution/types.h>

class TripodBossStepPoint;

class TripodBossStepSequence {
public:
    /// @brief Creates a new `TripodBossStepSequence`.
    TripodBossStepSequence();

    void addStepPoint(TripodBossStepPoint*);
    s32 getCurrentLeg() const;
    s32 getCurrentWaitTime() const;
    TripodBossStepPoint* getCurrentStepPoint();
    void nextStep();
    bool isEmpty() const;
    void reset();

    /* 0x00 */ TripodBossStepPoint* mStepPoints[32];
    /* 0x80 */ s32 mCurrentPoint;
    /* 0x84 */ s32 mPointNum;
    /* 0x88 */ bool _88;
};
