#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/nwc24/NWC24Manage.h"
#ifndef RVL_SDK_NWC24_MANAGE_H
#define RVL_SDK_NWC24_MANAGE_H
#include "revolution/types.h"
#if defined(PETARI_NATIVE) && !defined(__cplusplus)
#include <stdlib.h>
#else
#include <cstdlib>
#endif

#include "revolution/nwc24/NWC24Types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define NWC24i_IO_BUFFER_SIZE 512
#define NWC24i_STRING_WORK_SIZE 1024
#define NWC24i_PATH_WORK_SIZE 256

#define NWC24_WORK_PUBLIC_SIZE 0x4000
typedef struct NWC24Work {
    u8 data[NWC24_WORK_PUBLIC_SIZE];
} NWC24Work;

NWC24Err NWC24OpenLib(void* pWork);
NWC24Err NWC24CloseLib(void);
s32 NWC24GetErrorCode(void);
BOOL NWC24IsMsgLibOpened(void);
BOOL NWC24IsMsgLibOpenedByTool(void);
BOOL NWC24IsMsgLibOpenBlocking(void);
NWC24Err NWC24BlockOpenMsgLib(BOOL block);

#ifdef __cplusplus
}
#endif
#endif
