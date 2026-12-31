#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MarioSubMeter.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class SubMeterLayout;

class MarioSubMeter : public NameObj {
public:
    MarioSubMeter(const char* pName);

    virtual ~MarioSubMeter();
    virtual void init(const JMapInfoIter& rIter);

    void setBeeLifeRatio(f32);
    void setWaterLifeRatio(f32);
    void activeSubMeterBee();
    void activeSubMeterWater();
    void frameOutSubMeter();
    void activate();
    void deactivate();

    /* 0x0C */ SubMeterLayout* mFlyMeter;
    /* 0x10 */ SubMeterLayout* mAirMeter;
    /* 0x14 */ SubMeterLayout* mActiveMeter;
};
