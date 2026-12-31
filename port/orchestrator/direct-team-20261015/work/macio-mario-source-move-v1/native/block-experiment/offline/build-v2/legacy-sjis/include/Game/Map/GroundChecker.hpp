#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/GroundChecker.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class GroundChecker : public LiveActor {
public:
    GroundChecker(const char*, f32, f32);

    void bringFriction(f32, f32);

    /* 0x8C */ f32 _8C;
    /* 0x90 */ f32 _90;
};
