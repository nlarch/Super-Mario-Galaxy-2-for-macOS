#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/LavaBallRisingPlanetLava.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class LavaBallRisingPlanetLava : public MapObjActor {
public:
    LavaBallRisingPlanetLava(const char*);

    virtual ~LavaBallRisingPlanetLava();
    virtual void init(const JMapInfoIter&);

    void exeWait();
    void exeScaleUp();
    void exeScaleDown();
};
