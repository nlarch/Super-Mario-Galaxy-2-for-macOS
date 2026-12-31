#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JAUSoundInfo.hpp"
#pragma once

#include "JSystem/JAudio2/JAISound.hpp"
#include "JSystem/JAudio2/JAISoundInfo.hpp"
#include "JSystem/JAudio2/JASGlobal.hpp"

class JAUSoundInfo : public JASGlobalInstance< JAUSoundInfo > {
public:
    enum DataType {
        DATA_SE = 0x50,
        DATA_BGM = 0x60,
        DATA_STREAM = 0x70,
    };

    JAUSoundInfo(bool set) : JASGlobalInstance< JAUSoundInfo >(set) {};

    virtual u16 getAudibleSw(JAISoundID) const = 0;
    virtual u16 getBgmSeqResourceID(JAISoundID) const = 0;
};
