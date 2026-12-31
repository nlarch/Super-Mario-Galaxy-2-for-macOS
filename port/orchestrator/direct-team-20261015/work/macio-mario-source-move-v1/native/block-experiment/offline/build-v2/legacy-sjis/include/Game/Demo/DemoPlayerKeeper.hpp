#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoPlayerKeeper.hpp"
#pragma once

#include "Game/Demo/DemoExecutor.hpp"

class DemoPlayerInfo {
public:
    DemoPlayerInfo();

    const char* mPartName;  // 0x0
    const char* mPosName;   // 0x4
    const char* mBckName;   // 0x8
};

class DemoPlayerKeeper {
public:
    DemoPlayerKeeper(const DemoExecutor*);
    void update();
    bool isExistPosName() const;
    void executePlayer(const DemoPlayerInfo*) const;

    const DemoExecutor* mExecutor;  // 0x0
    s32 mNumPlayerInfos;            // 0x4
    DemoPlayerInfo* mPlayerInfos;   // 0x8
};
