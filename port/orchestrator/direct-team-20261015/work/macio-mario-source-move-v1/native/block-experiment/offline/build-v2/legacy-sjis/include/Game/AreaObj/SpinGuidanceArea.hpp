#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/SpinGuidanceArea.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class SpinGuidanceArea : public AreaObj {
public:
    SpinGuidanceArea(int, const char*);

    virtual ~SpinGuidanceArea();
    virtual void init(const JMapInfoIter&);
};
