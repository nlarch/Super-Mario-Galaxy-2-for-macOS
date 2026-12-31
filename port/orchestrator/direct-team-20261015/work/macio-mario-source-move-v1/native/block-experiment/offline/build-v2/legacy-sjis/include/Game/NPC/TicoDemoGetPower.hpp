#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TicoDemoGetPower.hpp"
#pragma once

#include "Game/System/NerveExecutor.hpp"

class JMapInfoIter;
class Tico;

class TicoDemoGetPower : public NerveExecutor {
public:
    TicoDemoGetPower(Tico*, const JMapInfoIter&);

    void startDemo();

    void exeWait();
    void exeDemo();

    /* 0x08 */ Tico* mHost;
};
