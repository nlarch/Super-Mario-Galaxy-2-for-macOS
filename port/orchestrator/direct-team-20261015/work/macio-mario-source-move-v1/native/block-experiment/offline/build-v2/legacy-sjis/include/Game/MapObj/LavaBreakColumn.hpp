#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/LavaBreakColumn.hpp"
#pragma once

#include "Game/MapObj/AnmModelObj.hpp"

class LavaBreakColumn : public AnmModelSwitchMoveEndKill {
public:
    LavaBreakColumn(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void makeActorAppeared();
    virtual void control();

    /* 0xD0 */ TVec3f mEffectPos;
    /* 0xDC */ bool mIsPillarFallen;
};
