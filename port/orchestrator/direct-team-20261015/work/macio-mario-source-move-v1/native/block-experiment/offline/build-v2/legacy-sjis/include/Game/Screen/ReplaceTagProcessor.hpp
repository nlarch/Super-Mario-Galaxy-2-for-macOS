#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/ReplaceTagProcessor.hpp"
#pragma once

#include <cstdarg>
#include <revolution/types.h>

class MessageEditorMessageTag;

namespace ReplaceTagProcessor {
    u32 Replace(PetariChar16* pDst, const PetariChar16* pSrc);
    u32 ReplaceArgs(PetariChar16* pDst, const PetariChar16* pSrc, va_list args);
    u32 exePictureGroup(PetariChar16* pDst, const MessageEditorMessageTag& rTag);
    u32 exeStringGroup(PetariChar16* pDst, const MessageEditorMessageTag& rTag, va_list args);
    u32 exeNumberGroup(PetariChar16* pDst, const MessageEditorMessageTag& rTag, va_list args);
    u32 exeLocalizeGroup(PetariChar16* pDst, const MessageEditorMessageTag& rTag);
    u32 exeLocalizeGroupPlayerName(PetariChar16* pDst, u8 form);
    u32 exeRaceTimeGroup(PetariChar16* pDst, const MessageEditorMessageTag& rTag);
}  // namespace ReplaceTagProcessor

namespace ReplaceTagFunction {
    u32 ReplaceArgs(PetariChar16* pDst, s32 length, const PetariChar16* pFormat, ...);
}
