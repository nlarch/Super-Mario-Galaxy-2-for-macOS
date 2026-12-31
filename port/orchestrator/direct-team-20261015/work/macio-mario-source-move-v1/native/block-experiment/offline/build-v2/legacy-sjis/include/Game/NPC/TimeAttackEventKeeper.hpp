#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TimeAttackEventKeeper.hpp"
#pragma once

class LiveActor;

class TimeAttackEventKeeper {
public:
    /// @brief Creates a new `TimeAttackEventKeeper`.
    TimeAttackEventKeeper();

    void init(bool);
    void startEventIfExecute();
    void endEvent();

private:
    /* 0x00 */ LiveActor* _0;
};
