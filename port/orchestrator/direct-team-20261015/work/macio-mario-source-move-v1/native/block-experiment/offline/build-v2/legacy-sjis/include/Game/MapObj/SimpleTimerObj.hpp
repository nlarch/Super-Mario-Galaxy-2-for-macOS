#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SimpleTimerObj.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class FlashingCtrl;

class SimpleTimerObj : public MapObjActor {
public:
    SimpleTimerObj(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void kill();
    virtual void control();

    void exeTimer();

    /* 0xC4 */ FlashingCtrl* mFlashingCtrl;
    /* 0xC8 */ s32 mTimeLimit;
    /* 0xCC */ s32 mTimeLeft;
};
