#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Ride/JumpBranch.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class SwingRopePoint;

class JumpBranch : public LiveActor {
public:
    JumpBranch(const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual void updateHitSensor(HitSensor* pSensor);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeWait();
    void exeWaitInvalid();
    void exeBind();

    bool updateBind();

    /* 0x8C */ TVec3f mCenter;
    /* 0x98 */ TVec3f mSide;
    /* 0xA4 */ TVec3f mUp;
    /* 0xB0 */ TVec3f mFront;
    /* 0xBC */ LiveActor* mRider;
    /* 0xC0 */ SwingRopePoint* mSwingPoint;
    /* 0xC4 */ bool mSwingReverse;
};
