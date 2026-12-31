#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/TimerMoveWall.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"
#include "Game/MapObj/MapObjActorInitInfo.hpp"

class TimerMoveWall : public MapObjActor {
public:
    TimerMoveWall(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&);

    void startMove();

    void exeWait();
    void exeMove();

    /* 0xC4 */ s32 mTimer;
    /* 0xC8 */ f32 mMoveLenght;
};
