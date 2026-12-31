#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/AstroDomeDemoAstroGalaxy.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class AstroDomeDemoAstroGalaxy : public MapObjActor {
public:
    AstroDomeDemoAstroGalaxy(const char*);

    virtual void init(const JMapInfoIter&);
};
