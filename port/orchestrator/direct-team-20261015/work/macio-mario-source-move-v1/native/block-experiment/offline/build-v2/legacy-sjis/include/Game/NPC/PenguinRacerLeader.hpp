#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/PenguinRacerLeader.hpp"
#pragma once

#include "Game/NPC/PenguinRacer.hpp"

class ActorCameraInfo;
class TakeOutStar;

class PenguinRacerLeader : public PenguinRacer {
public:
    PenguinRacerLeader(const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual void resetRacer(const RaceManager* pRaceManager);
    virtual void exitRacer();

    bool branchFunc(u32);
    bool eventFunc(u32);

    void exeWait();
    void exePre();
    void exeReady();
    void exePost();
    void exeTalk();
    void exeTakeOutStar();

    /* 0x190 */ TakeOutStar* mTakeOutStar;
    /* 0x194 */ ActorCameraInfo* mCameraInfo;
};
