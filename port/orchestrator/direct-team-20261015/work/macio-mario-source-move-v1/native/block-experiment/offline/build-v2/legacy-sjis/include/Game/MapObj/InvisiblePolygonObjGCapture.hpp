#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/InvisiblePolygonObjGCapture.hpp"
#pragma once

#include "Game/MapObj/InvisiblePolygonObj.hpp"

class InvisiblePolygonObjGCapture : public InvisiblePolygonObj {
public:
    InvisiblePolygonObjGCapture(const char*);

    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);
};