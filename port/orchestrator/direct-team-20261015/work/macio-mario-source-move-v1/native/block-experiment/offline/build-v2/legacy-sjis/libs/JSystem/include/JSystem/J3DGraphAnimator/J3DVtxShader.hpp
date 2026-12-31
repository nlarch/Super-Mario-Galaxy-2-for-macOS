#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/J3DGraphAnimator/J3DVtxShader.hpp"
#pragma once

#include <revolution/types.h>

class J3DModel;
class J3DModelData;

class J3DVtxShader {
public:
    J3DVtxShader() : _4() {
    }

    virtual void calc(J3DModel*) = 0;
    virtual void setup(J3DModelData*) {
    }

    virtual ~J3DVtxShader() {
    }

    /* 0x04 */ u32 _4;
};
