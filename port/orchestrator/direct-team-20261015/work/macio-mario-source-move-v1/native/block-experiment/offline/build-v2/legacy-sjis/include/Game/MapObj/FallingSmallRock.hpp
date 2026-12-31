#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/FallingSmallRock.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class FallingSmallRock : public LiveActor {
public:
    FallingSmallRock(const char*);

    virtual ~FallingSmallRock();
    virtual void init(const JMapInfoIter&);
    virtual void startClipped();
    virtual void endClipped();

    void exeMove();
    inline void exeWait();
};
