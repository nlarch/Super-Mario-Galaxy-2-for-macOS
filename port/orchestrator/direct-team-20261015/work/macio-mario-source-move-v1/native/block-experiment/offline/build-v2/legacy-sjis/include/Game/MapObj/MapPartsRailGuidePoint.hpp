#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/MapPartsRailGuidePoint.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MapPartsRailGuidePoint : public LiveActor {
public:
    MapPartsRailGuidePoint(const LiveActor*, const char*, f32, bool);
    MapPartsRailGuidePoint(const LiveActor*, const char*, int, bool);

    virtual ~MapPartsRailGuidePoint();
    virtual void init(const JMapInfoIter&);

    f32 _8C;
    bool _90;
};