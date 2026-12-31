#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MarioMeter.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class MeterLayout;
class SuddenDeathMeter;

class MarioMeter : public NameObj {
public:
    MarioMeter(const char*);

    virtual ~MarioMeter();
    virtual void init(const JMapInfoIter& rIter);

    void initLifeCount(s32);
    void setLifeCount(s32);
    void powerUp();
    void requestForceAppearHPMeter();
    void requestPlayerMoving();
    void requestPlayerStopped();
    void activate();
    void deactivate();

    /* 0x0C */ MeterLayout* mHitPointMeter;
    /* 0x10 */ SuddenDeathMeter* mSuddenDeathMeter;
    /* 0x14 */ bool mUseSuddenDeath;
};
