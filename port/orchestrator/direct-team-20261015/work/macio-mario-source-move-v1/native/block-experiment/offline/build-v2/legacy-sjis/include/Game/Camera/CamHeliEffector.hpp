#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Camera/CamHeliEffector.hpp"
#pragma once

#include <revolution/types.h>

class CameraMan;

class CamHeliEffector {
public:
    CamHeliEffector();

    void update(CameraMan*);

    /* 0x0 */ s32 _0;
    /* 0x4 */ f32 _4;
};
