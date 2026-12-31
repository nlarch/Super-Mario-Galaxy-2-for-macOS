#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossStinkBugBombHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class BossStinkBugBomb;

class BossStinkBugBombHolder : public DeriveActorGroup< BossStinkBugBomb > {
public:
    /// @brief Creates a new `BossStinkBugBombHolder`.
    /// @param pHost A pointer to the owning actor instance.
    BossStinkBugBombHolder(LiveActor* pHost);
};
