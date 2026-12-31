#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ItemAppearStone.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ItemAppearStone : public LiveActor {
public:
    ItemAppearStone(const char*);

    virtual ~ItemAppearStone();
    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual void calcAndSetBaseMtx();

    void exeWait();
};
