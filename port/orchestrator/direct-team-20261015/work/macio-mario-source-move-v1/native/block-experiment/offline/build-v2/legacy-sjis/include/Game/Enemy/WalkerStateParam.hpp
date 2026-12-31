#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/WalkerStateParam.hpp"
#pragma once

#include <revolution.h>

class WalkerStateParam {
public:
    WalkerStateParam();

    /* 0x00 */ f32 mGravityAccel;
    /* 0x04 */ f32 mAirFriction;
    /* 0x08 */ f32 mGroundFriction;
    /* 0x0C */ f32 mPlayerNearDistance;
    /* 0x10 */ f32 mPlayerSightFanDegreeH;
    /* 0x14 */ f32 mPlayerSightFanDegreeV;
};
