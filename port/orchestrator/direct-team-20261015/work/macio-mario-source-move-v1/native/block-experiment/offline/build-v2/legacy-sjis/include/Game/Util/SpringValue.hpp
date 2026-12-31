#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/SpringValue.hpp"
#pragma once

#include <revolution.h>

class SpringValue {
public:
    SpringValue();
    SpringValue(f32, f32, f32, f32, f32);

    void setParam(f32, f32, f32, f32, f32);
    f32 update();

    void reset();

    f32 mRestValue;
    f32 mSpringValue;
    f32 mAccelFactor;
    f32 mDamping;
    f32 mVelocity;
};
