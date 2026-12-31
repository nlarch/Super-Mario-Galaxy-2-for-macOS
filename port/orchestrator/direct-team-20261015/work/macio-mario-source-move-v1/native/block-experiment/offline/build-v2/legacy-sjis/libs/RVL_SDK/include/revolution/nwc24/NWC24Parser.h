#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/RVL_SDK/include/revolution/nwc24/NWC24Parser.h"
#ifndef RVL_SDK_NWC24_PARSER_H
#define RVL_SDK_NWC24_PARSER_H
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

const char* NWC24GetMIMETypeStr(NWC24MIMEType type);
const char* NWC24GetCharsetStr(NWC24Charset charset);
const char* NWC24GetEncodingStr(NWC24Encoding encoding);

#ifdef __cplusplus
}
#endif
#endif
