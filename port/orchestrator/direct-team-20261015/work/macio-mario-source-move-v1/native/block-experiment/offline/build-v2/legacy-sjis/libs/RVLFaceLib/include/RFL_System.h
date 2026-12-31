#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVLFaceLib/include/RFL_System.h"
#ifndef RVL_FACE_LIBRARY_SYSTEM_H
#define RVL_FACE_LIBRARY_SYSTEM_H
#include "RFL_Types.h"
#include <revolution/types.h>
#ifdef __cplusplus
extern "C" {
#endif

u32 RFLGetWorkSize(BOOL deluxeTex);
RFLErrcode RFLInitResAsync(void* workBuffer, void* resBuffer, u32 resSize,
                           BOOL deluxeTex);
RFLErrcode RFLInitRes(void* workBuffer, void* resBuffer, u32 resSize,
                      BOOL deluxeTex);
void RFLExit(void);
BOOL RFLAvailable(void);
RFLErrcode RFLGetAsyncStatus(void);
s32 RFLGetLastReason(void);
RFLErrcode RFLWaitAsync(void);

#ifdef __cplusplus
}
#endif
#endif
