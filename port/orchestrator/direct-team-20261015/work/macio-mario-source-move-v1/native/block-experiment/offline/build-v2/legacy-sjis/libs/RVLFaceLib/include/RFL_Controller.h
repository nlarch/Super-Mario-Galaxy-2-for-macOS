#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVLFaceLib/include/RFL_Controller.h"
#ifndef RVL_FACE_LIBRARY_CONTROLLER_H
#define RVL_FACE_LIBRARY_CONTROLLER_H
#include "RFL_Types.h"
#include <revolution/types.h>
#ifdef __cplusplus
extern "C" {
#endif

RFLErrcode RFLLoadControllerAsync(s32 chan);
BOOL RFLIsAvailableControllerData(s32 chan, u16 index);

#ifdef __cplusplus
}
#endif
#endif
