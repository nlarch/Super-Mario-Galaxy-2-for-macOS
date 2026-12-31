#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SeesawMoveNut.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class SeesawMoveNut : public MapObjActor {
public:
    SeesawMoveNut(const char*);

    virtual void init(const JMapInfoIter&);

    void exeHalfway();
    void exeEdge();
    void autoBackHome();
    bool isEnableStart() const;
    bool isAtEdge() const;

    /* 0xC4 */ f32 mSpeed;
    /* 0xC8 */ f32 mPrevAngularSpeed;
    /* 0xCC */ s32 _CC;
};
