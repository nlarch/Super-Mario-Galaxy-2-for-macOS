#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/SunLightArea.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class SunLightArea : public AreaObj {
public:
    SunLightArea(int, const char*);

    virtual const char* getManagerName() const {
        return "SunLightArea";
    }
};
