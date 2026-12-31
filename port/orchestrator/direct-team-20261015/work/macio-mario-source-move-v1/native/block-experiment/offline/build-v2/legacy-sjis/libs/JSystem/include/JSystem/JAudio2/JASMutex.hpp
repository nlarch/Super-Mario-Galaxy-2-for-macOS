#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASMutex.hpp"
#pragma once

#include <revolution/os/OSMutex.h>

class JASMutexLock {
public:
    inline JASMutexLock(OSMutex* mutex) {
        mMutex = mutex;
        OSLockMutex(mMutex);
    }
    inline ~JASMutexLock() {
        OSUnlockMutex(mMutex);
    }

    /* 0x0 */ OSMutex* mMutex;
};
