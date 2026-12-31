#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudTrackController.hpp"
#pragma once

#include "Game/AudioLib/AudFader.hpp"

class JAISoundHandle;

class AudTrackController {
public:
    /// @brief Creates a new `AudTrackController`.
    AudTrackController();

    ~AudTrackController() {};

    void start(JAISoundHandle*);
    void stop();
    void mute();
    void unmute();
    void setMuteState(u8, s32, bool);
    void update();
    void muteIfVolumeZero();

    /* 0x00 */ s32 mTrackNo;
    /* 0x04 */ JAISoundHandle* mHandle;
    /* 0x08 */ AudFader mFader;
    /* 0x14 */ f32 mVolume;
    /* 0x18 */ bool mAutoMute;
};
