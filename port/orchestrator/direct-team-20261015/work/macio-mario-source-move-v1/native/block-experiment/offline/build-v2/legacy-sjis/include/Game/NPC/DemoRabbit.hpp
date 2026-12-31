#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/DemoRabbit.hpp"
#pragma once

#include "Game/NPC/NPCActor.hpp"

class DemoRabbit : public NPCActor {
public:
    DemoRabbit(const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual void initAfterPlacement();
    virtual void control();

    static void makeArchiveList(NameObjArchiveListCollector*, const JMapInfoIter&);
    void fadeOut();
    void fadeIn();
    void updateStopVelocity();
    void updateNormalVelocity();
    void updateRun(const TVec3f&, bool);
    void updateJump();
    bool tryGuide();
    bool tryWait();
    bool tryGoal();

    void exeAppear();
    void exeDemo();
    void exeTalk();
    void exeWait();
    void exeGoal();
    void exeGuide();
    void exeRunaway();
    void exeChange();
    void exeStartBGM();

    /* 0x15C */ TVec3f mFrontVec;
    /* 0x158 */ s32 mAirTimer;
};
