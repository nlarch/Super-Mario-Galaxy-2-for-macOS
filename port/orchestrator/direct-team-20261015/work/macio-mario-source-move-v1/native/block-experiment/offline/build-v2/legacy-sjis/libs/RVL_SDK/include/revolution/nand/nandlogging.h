#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/nand/nandlogging.h"
#ifndef NANDLOGGING_H
#define NANDLOGGING_H

#include "revolution/os.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*NANDLoggingCallback)(BOOL);

BOOL NANDLoggingAddMessageAsync(NANDLoggingCallback, const char *, ...);

#ifdef __cplusplus
}
#endif

#endif // NANDLOGGING_H