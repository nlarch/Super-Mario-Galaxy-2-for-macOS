#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PowerStarAppearPoint.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ActorCameraInfo;

class PowerStarAppearPoint : public LiveActor {
public:
    /// @brief Creates a new `PowerStarAppearPoint`.
    /// @param pName A pointer to the null-terminated name of the object.
    PowerStarAppearPoint(const char* pName);

    virtual ~PowerStarAppearPoint();
    virtual void init(const JMapInfoIter& rIter);

    /* 0x8C */ ActorCameraInfo* mCameraInfo;
};
