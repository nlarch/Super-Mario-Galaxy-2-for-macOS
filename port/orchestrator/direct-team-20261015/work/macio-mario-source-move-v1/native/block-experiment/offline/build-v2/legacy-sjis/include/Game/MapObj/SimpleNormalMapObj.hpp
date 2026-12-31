#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SimpleNormalMapObj.hpp"
#pragma once

#include "Game/MapObj/NormalMapBase.hpp"

class SimpleNormalMapObj : public NormalMapBase {
public:
    SimpleNormalMapObj(const char*);

    virtual void init(const JMapInfoIter&);
};
