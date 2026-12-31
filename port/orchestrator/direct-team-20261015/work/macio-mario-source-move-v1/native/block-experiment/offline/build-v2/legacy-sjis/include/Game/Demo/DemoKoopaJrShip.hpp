#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoKoopaJrShip.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class KoopaJr;

class DemoKoopaJrShip : public LiveActor {
public:
    /// @brief Creates a new `DemoKoopaJrShip`.
    /// @param pName A pointer to the null-terminated name of the object.
    DemoKoopaJrShip(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void control();

    void exeAppear();
    void exeTalk();
    void exeFlyAway();
    void initAnimID(const JMapInfoIter& rIter);
    void createKoopaJrObj(const JMapInfoIter& rIter);
    bool tryDemoEnd() NO_INLINE;
    void startEntryAnim();
    void startLeaveAnim();

    /* 0x8C */ KoopaJr* mKoopaJrObj;
    /* 0x90 */ s32 mAnimCameraIndex;
};
