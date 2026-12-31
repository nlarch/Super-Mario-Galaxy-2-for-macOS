#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/HazeCube.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class HazeCube : public AreaObj {
public:
    HazeCube(int, const char*);

    virtual void init(const JMapInfoIter&);

    virtual const char* getManagerName() const {
        return "HazeCube";
    }

    /* 0x3C */ f32 mDistance;
};
