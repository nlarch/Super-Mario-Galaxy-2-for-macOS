#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JSupport/JSURandomInputStream.hpp"
#pragma once

#include "JSystem/JSupport/JSUInputStream.hpp"

class JSURandomInputStream : public JSUInputStream {
public:
    JSURandomInputStream() {
    }

    virtual ~JSURandomInputStream() {};

    virtual s32 getAvailable() const {
        return getLength() - getPosition();
    }

    virtual s32 skip(s32);
    virtual u32 readData(void*, s32) = 0;
    virtual s32 getLength() const = 0;
    virtual s32 getPosition() const = 0;
    virtual s32 seekPos(s32, JSUStreamSeekFrom) = 0;

    s32 seek(s32, JSUStreamSeekFrom);
};
