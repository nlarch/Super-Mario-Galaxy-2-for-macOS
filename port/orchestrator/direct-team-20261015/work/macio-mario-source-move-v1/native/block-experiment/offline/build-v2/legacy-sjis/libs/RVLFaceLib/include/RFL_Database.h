#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVLFaceLib/include/RFL_Database.h"
#ifndef RVL_FACE_LIBRARY_DATABASE_H
#define RVL_FACE_LIBRARY_DATABASE_H
#include "RFL_Types.h"
#include <revolution/types.h>
#ifdef __cplusplus
extern "C" {
#endif

BOOL RFLIsAvailableOfficialData(u16 index);
BOOL RFLSearchOfficialData(const RFLCreateID* id, u16* index);

#ifdef __cplusplus
}
#endif
#endif
