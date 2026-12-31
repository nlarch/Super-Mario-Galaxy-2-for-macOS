#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaWaitStart.hpp"
#pragma once

#include "Game/Boss/PoltaActionBase.hpp"

class PoltaWaitStart : public PoltaActionBase {
public:
    PoltaWaitStart(Polta*);

    virtual ~PoltaWaitStart();
    virtual void appear();
};
