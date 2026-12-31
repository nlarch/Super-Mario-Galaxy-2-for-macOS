#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaViewSwitchKeeper.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class KoopaViewSwitchKeeper : public LiveActor {
public:
    KoopaViewSwitchKeeper(const char* pName);

    virtual ~KoopaViewSwitchKeeper();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
};
