#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudLimitedSound.hpp"
#pragma once

#include <JSystem/JAudio2/JAISound.hpp>
#include <revolution/types.h>

class AudLimitedSoundInfo {
public:
    /// @brief Creates a new `AudLimitedSoundInfo`.
    AudLimitedSoundInfo();

    void init();
    void set(JAISoundID, s32);
    void update();
    bool isFree();

    /* 0x00 */ JAISoundID mSoundID;
    /* 0x04 */ s32 mDelay;
};
