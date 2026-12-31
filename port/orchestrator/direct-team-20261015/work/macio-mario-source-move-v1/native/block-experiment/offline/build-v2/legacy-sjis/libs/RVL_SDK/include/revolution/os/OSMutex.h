#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSMutex.h"
#ifndef OSMUTEX_H
#define OSMUTEX_H

#ifdef __cplusplus
extern "C" {
#endif

#include "revolution/os/OSThread.h"

struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    s32 count;
    OSMutexLink link;
};

struct OSCond {
    OSThreadQueue queue;
};

void OSInitMutex(OSMutex *);
void OSLockMutex(OSMutex *);
void OSUnlockMutex(OSMutex *);
BOOL OSTryLockMutex(OSMutex *);

#ifdef __cplusplus
}
#endif

#endif // OSMUTEX_H