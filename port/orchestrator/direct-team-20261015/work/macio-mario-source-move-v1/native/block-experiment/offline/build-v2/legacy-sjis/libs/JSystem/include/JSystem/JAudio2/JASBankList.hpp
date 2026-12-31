#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASBankList.hpp"
#pragma once

#include <revolution/types.h>

class JASBank;

class JASBankList {
public:
    JASBankList(){};

    virtual JASBank* getBank(u32) const = 0;
};
