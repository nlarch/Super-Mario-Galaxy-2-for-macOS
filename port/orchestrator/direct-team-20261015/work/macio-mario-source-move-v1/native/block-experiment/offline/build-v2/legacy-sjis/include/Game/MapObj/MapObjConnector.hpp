#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/MapObjConnector.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class MapObjConnector {
public:
    MapObjConnector(LiveActor*);

    bool attachToUnder();
    bool attachToBack();
    bool attach(const TVec3f&);
    void connect();
    void connect(LiveActor*);

    /* 0x0 */ LiveActor* mHost;
    /* 0x4 */ CollisionParts* mParts;
    /* 0x8 */ TMtx34f _8;
};
