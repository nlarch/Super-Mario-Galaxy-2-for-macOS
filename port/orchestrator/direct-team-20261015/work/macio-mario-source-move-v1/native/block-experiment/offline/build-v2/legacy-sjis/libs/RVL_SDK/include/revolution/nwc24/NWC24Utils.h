#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/nwc24/NWC24Utils.h"
#ifndef RVL_SDK_NWC24_UTILS_H
#define RVL_SDK_NWC24_UTILS_H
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

void NWC24Data_Init(NWC24Data* pData);
void NWC24Data_SetDataP(NWC24Data* pData, const void* pPtr, u32 size);
void NWC24Date_Init(NWC24Date* pDate);

#ifdef __cplusplus
}
#endif
#endif
