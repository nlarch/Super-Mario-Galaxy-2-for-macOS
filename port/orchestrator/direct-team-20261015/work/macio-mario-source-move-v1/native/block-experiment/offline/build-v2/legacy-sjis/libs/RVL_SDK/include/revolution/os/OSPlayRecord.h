#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSPlayRecord.h"
#ifndef OSPLAYRECORD_H
#define OSPLAYRECORD_H

#include "revolution/types.h"
#include "revolution/os/OSTime.h"

typedef struct {
    u32 checkSum;
    u16 titleName[2][21];
    OSTime playStartTime;
    OSTime playTime;
    char gameCode[4];
    char companyCode[2];
    char res[18];
} OSPlayRecord;

void __OSStartPlayRecord(void);
void __OSStopPlayRecord(void);

#endif // OSPLAYRECORD_H