#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSResetSW.h"
#ifndef OSRESETSW_H
#define OSRESETSW_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*OSResetCallback)(void);
typedef void (*OSPowerCallback)(void);

BOOL OSGetResetButtonState(void);

OSResetCallback OSSetResetCallback(OSResetCallback);
OSPowerCallback OSSetPowerCallback(OSPowerCallback);

#ifdef __cplusplus
}
#endif

#endif // OSRESETSW_H