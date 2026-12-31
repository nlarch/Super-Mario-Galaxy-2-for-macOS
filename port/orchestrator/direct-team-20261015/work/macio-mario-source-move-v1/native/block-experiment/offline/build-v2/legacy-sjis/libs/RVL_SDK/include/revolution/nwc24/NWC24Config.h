#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/nwc24/NWC24Config.h"
#ifndef RVL_SDK_NWC24_CONFIG_H
#define RVL_SDK_NWC24_CONFIG_H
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

typedef enum { NWC24_IDCS_INITIAL, NWC24_IDCS_GENERATED, NWC24_IDCS_REGISTERED } NWC24IDCreationStage;

NWC24Err NWC24GetMyUserId(NWC24UserId* pUserId);
NWC24Err NWC24GenerateNewUserId(NWC24UserId* pUserId);
const char* NWC24GetAccountDomain(void);
const char* NWC24GetMBoxDir(void);
u32 NWC24GetAppId(void);
u16 NWC24GetGroupId(void);

#ifdef __cplusplus
}
#endif
#endif
