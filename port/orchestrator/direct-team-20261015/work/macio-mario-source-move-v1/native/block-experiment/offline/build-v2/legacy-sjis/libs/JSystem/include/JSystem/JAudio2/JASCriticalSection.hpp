#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASCriticalSection.hpp"
#pragma once

#include <revolution/os/OSInterrupt.h>

class JASCriticalSection {
public:
    JASCriticalSection() : mInterruptState(OSDisableInterrupts()) {};
    ~JASCriticalSection() {
        OSRestoreInterrupts(mInterruptState);
    }
    /* 0x00 */ BOOL mInterruptState;
};
