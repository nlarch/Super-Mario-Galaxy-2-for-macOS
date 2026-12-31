#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JSupport/JSUOutputStream.hpp"
#pragma once

#include "JSystem/JSupport/JSUIosBase.hpp"

class JSUOutputStream : public JSUIosBase {
public:
    JSUOutputStream() {
    }

    virtual ~JSUOutputStream() ATTRIBUTE_WEAK;
    virtual s32 skip(s32, s8);
    virtual s32 writeData(const void*, s32) = 0;

    s32 write(const void*, s32);

    inline void writeU8(u8 val) {
        write(&val, sizeof(u8));
    }

    inline void writeU16(u16 val) {
        write(&val, sizeof(u16));
    }

    inline void writeU32(u32 val) {
        write(&val, sizeof(u32));
    }

    // TODO: probably a lot of other helpers for different types
};
