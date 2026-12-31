#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudSpeakerWrap.hpp"
#pragma once

#include <revolution/types.h>

namespace AudSpeakerWrap {
    const char* getResName();
    u32 getRequiredHeapSize();
    void start(s32, s32);
    bool isPlayable(s32);
};  // namespace AudSpeakerWrap
