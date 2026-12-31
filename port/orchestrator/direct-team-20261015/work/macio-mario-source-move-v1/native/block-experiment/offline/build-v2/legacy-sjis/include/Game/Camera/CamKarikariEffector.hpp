#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Camera/CamKarikariEffector.hpp"
#pragma once

#include <revolution.h>

class CameraMan;

class CamKarikariEffector {
public:
    CamKarikariEffector();

    void update(CameraMan*);

    /* 0x00 */ s32 mCounter;
};
