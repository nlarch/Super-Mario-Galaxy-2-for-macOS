#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/GameAudio/AudStageBgmWrap.hpp"
#pragma once

#include <revolution/types.h>

class JAISoundID;

namespace AudStageBgmWrap {
    JAISoundID changeStageNameToSoundID(const char*, const char*, s32);
    JAISoundID getCometEventBgm(const char*);
    JAISoundID getKoopaFortressAppearBgm(const char*);
};  // namespace AudStageBgmWrap
