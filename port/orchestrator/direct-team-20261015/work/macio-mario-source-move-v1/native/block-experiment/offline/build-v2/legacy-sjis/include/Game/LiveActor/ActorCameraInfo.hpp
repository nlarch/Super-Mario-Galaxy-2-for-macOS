#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/LiveActor/ActorCameraInfo.hpp"
#pragma once

#include <revolution/types.h>

class JMapInfoIter;

class ActorCameraInfo {
public:
    ActorCameraInfo(const JMapInfoIter&);
    ActorCameraInfo(s32 cameraSetID = -1, s32 zoneID = 0);

    /* 0x0 */ s32 mCameraSetID;
    /* 0x4 */ s32 mZoneID;
};
