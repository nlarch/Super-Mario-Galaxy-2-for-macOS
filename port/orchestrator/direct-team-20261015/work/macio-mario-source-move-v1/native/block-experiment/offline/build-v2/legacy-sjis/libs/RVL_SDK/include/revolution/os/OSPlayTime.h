#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSPlayTime.h"
#ifndef OSPLAYTIME_H
#define OSPLAYTIME_H

#include "revolution/esp.h"

typedef enum {
    OSPLAYTIME_PERMANENT        = 0,
    OSPLAYTIME_LIMITED          = 1,
    OSPLAYTIME_LIMITED_LAUNCH   = 4,
    OSPLAYTIME_OTHER            = 9

} __OSPlayTimeType;

typedef void (*OSPlayTimeCallbackFunc)(void);

void __OSInitPlayTime(void);
BOOL __OSWriteExpiredFlagIfSet(void);
BOOL OSPlayTimeIsLimited(void);
s32 __OSGetPlayTime(ESTicketView *, __OSPlayTimeType *, u32 *);
BOOL __OSWriteExpiredFlag(void);

#endif // OSPLAYTIME_H
