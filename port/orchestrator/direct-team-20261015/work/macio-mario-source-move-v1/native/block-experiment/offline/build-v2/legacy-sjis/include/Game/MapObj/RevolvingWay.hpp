#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/RevolvingWay.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TQuat.hpp>

class RevolvingWay : public LiveActor {
public:
    RevolvingWay(const char*);

    virtual ~RevolvingWay();
    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void calcAndSetBaseMtx();

    void exeWait();
    void addAccelMoment();

    /* 0x0x8C */ TQuat4f mRotateQuat;
    /* 0x0x9C */ TVec3f mFriction;
    /* 0x0xA8 */ f32 mRadius;
};
