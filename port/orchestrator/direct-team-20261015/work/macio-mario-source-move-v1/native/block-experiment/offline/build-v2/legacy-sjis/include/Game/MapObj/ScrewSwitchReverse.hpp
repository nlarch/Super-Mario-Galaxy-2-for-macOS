#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ScrewSwitchReverse.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ScrewSwitchReverse : public LiveActor {
public:
    ScrewSwitchReverse(const char*);

    virtual void init(const JMapInfoIter&);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void updateBindActorMtx();
    void endBind();

    void exeWait();
    void exeAdjust();
    void exeScrew();

    /* 0x8C */ LiveActor* mHost;
    /* 0x90 */ bool mIsForceJump;  // Obj_arg0
};
