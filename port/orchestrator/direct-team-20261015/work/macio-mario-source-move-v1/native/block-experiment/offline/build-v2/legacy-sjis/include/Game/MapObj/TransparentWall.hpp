#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/TransparentWall.hpp"
#pragma once

#include "Game/MapObj/InvisiblePolygonObj.hpp"

class TransparentWall : public InvisiblePolygonObj {
public:
    TransparentWall(const char*);

    virtual ~TransparentWall();
    virtual void init(const JMapInfoIter&);
    virtual void control();

    s32 _BC;
    bool _C0;
};
