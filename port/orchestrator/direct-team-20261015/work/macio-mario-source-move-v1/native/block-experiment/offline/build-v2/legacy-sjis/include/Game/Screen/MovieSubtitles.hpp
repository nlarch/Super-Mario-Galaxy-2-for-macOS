#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MovieSubtitles.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class TalkTextFormer;

class MovieSubtitles : public LayoutActor {
public:
    MovieSubtitles(const char*, s32);

    virtual void appear();

    void exeWait();
    void exeTalk();
    void exeTalkWait();

private:
    /* 0x20 */ TalkTextFormer* mFormerText;
    /* 0x24 */ s32 mAppearTime;
};
