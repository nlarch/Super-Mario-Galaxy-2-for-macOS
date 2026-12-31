#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudBgmRhythmStrategy.hpp"
#pragma once

#include <revolution/types.h>

class AudBgm;
class JAISoundHandle;

class AudBgmRhythmStrategy {
public:
    /// @brief Creates a new `AudBgmRhythmStrategy`.
    AudBgmRhythmStrategy() : mBgmIdx(-1), mBgm() {};

    virtual bool set(AudBgm*, s32);

    void reject();
    bool setDominant();
    bool isDominant() const;

    /* 0x04 */ s32 mBgmIdx;
    /* 0x08 */ AudBgm* mBgm;
};
