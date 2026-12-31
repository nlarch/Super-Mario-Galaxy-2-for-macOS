#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/GameAudio/AudEffectDirector.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class AudEffectDirector : public NameObj {
public:
    AudEffectDirector();

    virtual void init(const JMapInfoIter& rIter);
    virtual void movement();

    void setEffectType(s32, s32);
    void setAudioEffectParam(s32);
    void playEffectSound(s32) NO_INLINE;

    s32 _C;
    s32 _10;
    s32 _14;
};
