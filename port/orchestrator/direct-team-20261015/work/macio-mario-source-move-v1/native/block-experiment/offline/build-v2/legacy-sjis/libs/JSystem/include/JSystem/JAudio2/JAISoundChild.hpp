#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JAISoundChild.hpp"
#pragma once

#include "JSystem/JAudio2/JAISoundParams.hpp"
#include "JSystem/JAudio2/JASHeapCtrl.hpp"

struct JASTrack;

struct JAISoundChild : JASPoolAllocObject< JAISoundChild > {
    void init();
    void mixOut(JASTrack*);
    void calc();

    JAISoundChild() {
        init();
    }

    JAISoundParamsMove* getMoveParams() {
        return &mMove;
    }

    /* 0x00 */ JAISoundParamsMove mMove;
    /* 0x50 */ JASSoundParams mParams;
};
