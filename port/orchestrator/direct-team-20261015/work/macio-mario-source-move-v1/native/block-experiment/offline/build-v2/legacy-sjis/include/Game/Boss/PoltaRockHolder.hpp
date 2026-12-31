#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaRockHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class PoltaRock;

class PoltaRockHolder : public DeriveActorGroup< PoltaRock > {
public:
    PoltaRockHolder();

    virtual ~PoltaRockHolder() {};
};
