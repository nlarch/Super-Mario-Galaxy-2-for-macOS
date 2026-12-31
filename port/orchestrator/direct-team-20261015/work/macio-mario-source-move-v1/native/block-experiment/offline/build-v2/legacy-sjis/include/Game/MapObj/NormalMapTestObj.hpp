#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/NormalMapTestObj.hpp"
#pragma once

#include "Game/MapObj/NormalMapBase.hpp"

class NormalMapTestObj : public NormalMapBase {
public:
    NormalMapTestObj(const char*);

    virtual ~NormalMapTestObj();
    virtual void init(const JMapInfoIter&);
};
