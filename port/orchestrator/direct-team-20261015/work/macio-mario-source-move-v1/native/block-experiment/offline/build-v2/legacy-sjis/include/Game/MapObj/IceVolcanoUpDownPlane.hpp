#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/IceVolcanoUpDownPlane.hpp"
#pragma once

#include "Game/MapObj/RailMoveObj.hpp"

class IceVolcanoUpDownPlane : public RailMoveObj {
public:
    IceVolcanoUpDownPlane(const char*);

    virtual ~IceVolcanoUpDownPlane();

    void move();
    bool tryCalcNearestPosToPlayer(TVec3f*) const;
    TVec3f* getSoundCalcPos();

    /* 0xD4 */ TVec3f mNearestPosToPlayer;
};
