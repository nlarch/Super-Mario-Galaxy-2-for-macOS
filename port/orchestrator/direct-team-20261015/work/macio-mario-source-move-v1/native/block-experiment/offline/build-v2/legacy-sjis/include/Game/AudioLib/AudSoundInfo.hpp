#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudSoundInfo.hpp"
#pragma once

#include <JSystem/JAudio2/JAUStdSoundInfo.hpp>

// TODO: JAUStdSoundInfo or just JAUSoundInfo?
class AudSoundInfo : public JAUSoundInfo {
public:
    u16 getSoundSw(JAISoundID) const;
    bool isLimitNumPlaying(JAISoundID) const;
    bool isLimitCountPlaying(JAISoundID) const;
    u16 getChordResIdBgm(JAISoundID) const;
    bool isRhythmBgm(JAISoundID) const;
    bool isFanfareSe(JAISoundID) const;
    bool isUseFxMix(JAISoundID) const;
    bool isUseLpf(JAISoundID) const;

    static AudSoundInfo* getInstance() {
        return static_cast< AudSoundInfo* >(JAUSoundInfo::getInstance());
    }
};
