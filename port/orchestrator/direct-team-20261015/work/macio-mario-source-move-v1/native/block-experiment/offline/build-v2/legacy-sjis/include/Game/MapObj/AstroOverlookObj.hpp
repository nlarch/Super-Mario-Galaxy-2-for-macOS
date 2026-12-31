#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/AstroOverlookObj.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class AstroOverlookObj : public LiveActor {
public:
    AstroOverlookObj(const char*);

    virtual ~AstroOverlookObj();
    virtual void control();

    u8 _8C;
};