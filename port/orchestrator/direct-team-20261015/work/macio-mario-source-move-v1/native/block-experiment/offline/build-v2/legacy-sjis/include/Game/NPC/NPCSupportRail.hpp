#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/NPCSupportRail.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class NPCSupportRail : public LiveActor {
public:
    /// @brief Creates a new `NPCSupportRail`.
    /// @param pName A pointer to the null-terminated name of the object.
    NPCSupportRail(const char* pName);

    virtual void init(const JMapInfoIter&);
};
