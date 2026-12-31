#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoPadRumbler.hpp"
#pragma once

#include <revolution/types.h>

class PadRumbleInfo {
public:
    s32 mStartFrame;    // 0x0
    const char* mName;  // 0x4
};

class DemoPadRumbler {
public:
    DemoPadRumbler(const char*);
    void update(s32);

    s32 mNumPadRumbleEntries;          // 0x0
    PadRumbleInfo* mPadRumbleEntries;  // 0x4
    s32 _8;
};
