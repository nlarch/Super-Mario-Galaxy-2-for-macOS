#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SideSpikeMoveStep.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class AnimScaleController;
class WalkerStateBindStarPointer;

class SideSpikeMoveStep : public MapObjActor {
public:
    SideSpikeMoveStep(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void exeWait();
    void exeDPDStop();
    void endDPDStop();
    void exeDPDStopSync();
    void endDPDStopSync();

private:
    /* 0xC4 */ AnimScaleController* mScaleController;
    /* 0xC8 */ WalkerStateBindStarPointer* mStateBindStarPointer;
    /* 0xCC */ TVec3f mRailClipping;
};
