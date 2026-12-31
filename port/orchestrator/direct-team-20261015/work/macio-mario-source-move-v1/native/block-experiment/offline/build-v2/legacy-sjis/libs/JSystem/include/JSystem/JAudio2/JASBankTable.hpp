#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASBankTable.hpp"
#pragma once

#include "JSystem/JAudio2/JASGadget.hpp"
#include "JSystem/JAudio2/JASGlobal.hpp"

#include "JSystem/JAudio2/JASBankList.hpp"

#include <revolution/types.h>

template < u32 LEN >
class JASBankTable : public JASBankList {
public:
    JASBankTable() : JASBankList(), mBanks() {
    }

    virtual JASBank* getBank(u32 idx) const {
        return mBanks.get(idx);
    }

    void registBank(u32 idx, JASBank* bank) {
        mBanks.set(idx, bank);
    }

    JASPtrArray< JASBank, LEN > mBanks;
};

class JASDefaultBankTable : public JASBankTable< 256 >, public JASGlobalInstance< JASDefaultBankTable > {
public:
    JASDefaultBankTable() : JASGlobalInstance(true) {
    }
};
