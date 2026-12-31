#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASRegisterParam.hpp"
#pragma once

#include <revolution/types.h>

class JASRegisterParam {
public:
    enum RegID { REG_A, REG_B, REG_S, REG_F, REG_X, REG_Y };

    JASRegisterParam();

    void init();
    void write(JASRegisterParam::RegID, u32);
    u32 read(JASRegisterParam::RegID);

    /* 0x0 */ u16 _0[14];
};
