#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/WaterPressure.hpp"
#pragma once

#include "Game/MapObj/PressureBase.hpp"

class ActorCameraInfo;

class WaterPressure : public PressureBase {
public:
    WaterPressure(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initBullet(const JMapInfoIter&);
    virtual bool shotBullet(f32);

    void calcGunPointFromCannon(TPos3f*);

    /* 0xC0 */ ActorCameraInfo* mCameraInfo;
    /* 0xC4 */ bool mIsInvalidSpinKill;
};
