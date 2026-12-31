#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaRestarterVs3.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class KoopaRestarterVs3 : public LiveActor {
public:
    KoopaRestarterVs3(const char* pName);

    virtual ~KoopaRestarterVs3();
    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
};
