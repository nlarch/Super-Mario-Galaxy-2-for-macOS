#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Gravity/GravityInfo.hpp"
#pragma once

#include "Game/Gravity/PlanetGravity.hpp"
#include <revolution.h>

class GravityInfo {
public:
    GravityInfo();

    void init();

    TVec3f mGravityVector;            // 0x0
    s32 mLargestPriority;             // 0xC
    PlanetGravity* mGravityInstance;  // 0x10
};
