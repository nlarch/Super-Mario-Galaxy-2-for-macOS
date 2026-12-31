#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderStateSwoon.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class TombSpider;

class TombSpiderStateSwoon : public ActorStateBase< TombSpider > {
public:
    TombSpiderStateSwoon(TombSpider*);

    virtual void init();
    virtual void appear();

    void exeStart();
    void exeLoop();
    void exeEnd();
};
