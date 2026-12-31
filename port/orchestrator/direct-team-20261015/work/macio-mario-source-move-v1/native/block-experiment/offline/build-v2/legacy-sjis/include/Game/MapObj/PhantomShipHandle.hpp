#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PhantomShipHandle.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MapPartsSeesaw1AxisRotator;

class PhantomShipHandle : public LiveActor {
public:
    PhantomShipHandle(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void calcAndSetBaseMtx();

    /* 0x8C */ MapPartsSeesaw1AxisRotator* mRotator;
};
