#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/ButlerExplain.hpp"
#pragma once

#include "Game/NPC/NPCActor.hpp"

class ButlerExplain : public NPCActor {
public:
    /// @brief Creates a new `ButlerExplain`.
    /// @param pName A pointer to the null-terminated name of the object.
    ButlerExplain(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void control();

    void startDemo();

    void exeDemo();
};
