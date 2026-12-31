#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TicoReading.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class TicoReading : public LiveActor {
public:
    TicoReading(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void kill();

    void exeWait();
};
