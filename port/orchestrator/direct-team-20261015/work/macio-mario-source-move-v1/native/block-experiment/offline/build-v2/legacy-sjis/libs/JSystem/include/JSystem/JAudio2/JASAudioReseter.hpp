#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASAudioReseter.hpp"
#pragma once

#include <revolution.h>

struct JASAudioReseter {
    JASAudioReseter();
    ~JASAudioReseter();
    bool start(u32, bool);
    void resume();
    s32 checkDone() const;
    s32 calc();
    static s32 callback(void*);

    /* 0x0 */ u32 mTime;
    /* 0x4 */ f32 mDSPLevel;
    /* 0x8 */ s32 mDoneFlag;
    /* 0xC */ bool mThreadStopFlag;
};
