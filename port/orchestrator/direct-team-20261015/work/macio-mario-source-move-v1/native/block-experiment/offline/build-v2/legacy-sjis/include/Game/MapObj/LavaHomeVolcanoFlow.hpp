#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/LavaHomeVolcanoFlow.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class LavaHomeVolcanoFlow : public LiveActor {
public:
    LavaHomeVolcanoFlow(const char*);

    virtual ~LavaHomeVolcanoFlow();
    virtual void init(const JMapInfoIter& rIter);
    virtual void startClipped();
    virtual void endClipped();

    void exeMove();
    void exeWait();
};
