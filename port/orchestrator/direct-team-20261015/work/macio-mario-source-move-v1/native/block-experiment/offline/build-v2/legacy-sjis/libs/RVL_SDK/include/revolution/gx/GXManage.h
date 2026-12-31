#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/gx/GXManage.h"
#ifndef GXMANAGE_H
#define GXMANAGE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "revolution/gx/GXEnum.h"
#include "revolution/gx/GXFifo.h"
#include "revolution/gx/GXStruct.h"
#include "revolution/types.h"


typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);

GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback);

void GXFlush(void);
void GXPixModeSync(void);
void GXDrawDone(void);
void GXSetMisc(GXMiscToken, u32);
void GXAbortFrame(void);
void GXSetDrawSync(u16 token);
void GXSetDrawDone(void);

#ifdef __cplusplus
}
#endif

#endif  // GXMANAGE_H
