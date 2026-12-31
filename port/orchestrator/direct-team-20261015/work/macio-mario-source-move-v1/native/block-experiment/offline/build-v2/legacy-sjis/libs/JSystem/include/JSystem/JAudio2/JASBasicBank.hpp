#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASBasicBank.hpp"
#pragma once

#include "JSystem/JAudio2/JASBank.hpp"
#include "JSystem/JAudio2/JASBasicInst.hpp"
#include "JSystem/JKernel/JKRHeap.hpp"

#define INST_NUM_MAX 0xF0

class JASBasicBank : public JASBank {
public:
    JASBasicBank();

    virtual ~JASBasicBank() {};
    virtual bool getInstParam(int, int, int, JASInstParam*) const;
    virtual u32 getType() const {
        return 'BSIC';
    }

    void newInstTable(u8, JKRHeap*);
    void setInst(int, JASInst*);
    JASInst* getInst(int) const;

    /* 0x8 */ JASInst* mInstTable[INST_NUM_MAX];
};
