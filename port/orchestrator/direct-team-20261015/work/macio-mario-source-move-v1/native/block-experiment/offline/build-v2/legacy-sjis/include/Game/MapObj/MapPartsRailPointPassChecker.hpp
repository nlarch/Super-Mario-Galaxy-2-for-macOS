#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/MapPartsRailPointPassChecker.hpp"
#pragma once

#include "Game/MapObj/MapPartsFunction.hpp"

class MapPartsRailPointPassChecker : public MapPartsFunction {
public:
    MapPartsRailPointPassChecker(LiveActor*);

    virtual ~MapPartsRailPointPassChecker();
    virtual void movement();
    virtual bool isWorking() const;
    virtual void start();
    virtual void end() {
    }

    bool isPassed() const;
    bool isReachedEnd() const;
    bool isPassedStartPoint() const;
    bool isPassedEndPoint() const;

    s32 mRailPointNo;  // 0x18
};