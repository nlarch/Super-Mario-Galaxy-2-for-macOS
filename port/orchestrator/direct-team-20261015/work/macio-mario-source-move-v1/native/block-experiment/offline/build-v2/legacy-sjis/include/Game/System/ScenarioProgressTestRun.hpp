#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/ScenarioProgressTestRun.hpp"
#pragma once

class GameDataHolder;

class ScenarioProgressTestRun {
public:
    /// @brief Creates a new `ScenarioProgressTestRun`.
    /// @param pHost The pointer to the owning container for persistent gameplay data.
    ScenarioProgressTestRun(GameDataHolder* pHost);

private:
    /// @brief The pointer to the owning container for persistent gameplay data.
    /* 0x00 */ GameDataHolder* mHost;
};
