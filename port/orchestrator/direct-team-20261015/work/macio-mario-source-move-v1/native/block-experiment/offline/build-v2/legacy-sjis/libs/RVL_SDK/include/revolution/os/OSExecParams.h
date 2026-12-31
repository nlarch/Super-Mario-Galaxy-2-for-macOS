#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSExecParams.h"
#ifndef OSEXECPARAMS_H
#define OSEXECPARAMS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "revolution/types.h"

typedef struct {
    BOOL valid;
    u32 restartCode;
    u32 bootDol;
    void* regionStart;
    void* regionEnd;
    BOOL argsUseDefault;
    void* argsAddr;
} OSExecParams;

void __OSGetExecParams(OSExecParams *);

#ifdef __cplusplus
}
#endif

#endif // OSEXECPARAMS_H