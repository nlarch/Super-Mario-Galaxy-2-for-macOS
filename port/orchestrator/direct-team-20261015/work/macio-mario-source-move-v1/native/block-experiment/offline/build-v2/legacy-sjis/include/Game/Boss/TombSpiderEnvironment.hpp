#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderEnvironment.hpp"
#pragma once

class LiveActor;
class PlanetMap;
class ModelObj;

class TombSpiderEnvironment {
public:
    TombSpiderEnvironment(LiveActor*);

    /* 0x00 */ LiveActor* mActor;
    /* 0x04 */ PlanetMap* mPlanet;
    /* 0x08 */ ModelObj* mCocoon;
};
