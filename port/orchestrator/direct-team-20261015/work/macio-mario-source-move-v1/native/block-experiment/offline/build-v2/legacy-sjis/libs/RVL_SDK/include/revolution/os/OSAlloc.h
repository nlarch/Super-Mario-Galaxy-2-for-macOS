#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/os/OSAlloc.h"
#ifndef OSALLOC_H
#define OSALLOC_H

#include "revolution/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int OSHeapHandle;
extern volatile OSHeapHandle __OSCurrHeap;

void* OSInitAlloc(void *, void *, int);
OSHeapHandle OSCreateHeap(void *, void *);

OSHeapHandle OSSetCurrentHeap(OSHeapHandle);

void OSFreeToHeap(OSHeapHandle, void *);

#ifdef __cplusplus
}
#endif

#endif // OSALLOC_H