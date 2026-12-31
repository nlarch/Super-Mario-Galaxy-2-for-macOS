#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSStateFlags.h"
#ifndef OSSTATEFLAGS_H
#define OSSTATEFLAGS_H

#include "revolution/types.h"

typedef struct {
    u32 checkSum;
    u8 lastBootApp;
    u8 lastShutdown;
    u8 lastDiscState;
    u8 menuMode;
    u8 reserved[24];
} OSStateFlags;

BOOL __OSWriteStateFlags(OSStateFlags *);
BOOL __OSReadStateFlags(OSStateFlags *);

#endif // OSSTATEFLAGS_H