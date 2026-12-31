#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossKameckBattlePattarn.hpp"
#pragma once

#include <revolution/types.h>

class BossKameckBattlePattarn {
public:
    BossKameckBattlePattarn(s32*, bool);

    void initPattarn(s32*);
    s32 goNextPattarn();

    s32* _0;
    s32 _4;
    u32 _8;
    s32 _C;
    bool _10;
};