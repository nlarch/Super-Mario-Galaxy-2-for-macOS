#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SubmarineSteam.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class SubmarineSteam : public LiveActor {
public:
    SubmarineSteam(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void startClipped();
    virtual void endClipped();
    virtual void attackSensor(HitSensor*, HitSensor*);

    void exeSteam();
    void exeWaitForSwitchOn();

    /* 0x8C */ TVec3f mUp;
};
