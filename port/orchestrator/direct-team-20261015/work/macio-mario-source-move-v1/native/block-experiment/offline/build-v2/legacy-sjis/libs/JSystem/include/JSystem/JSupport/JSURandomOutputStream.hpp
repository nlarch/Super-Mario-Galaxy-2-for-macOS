#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JSupport/JSURandomOutputStream.hpp"
#pragma once

#include "JSystem/JSupport/JSUOutputStream.hpp"

class JSURandomOutputStream : public JSUOutputStream {
public:
    JSURandomOutputStream() {
    }

    virtual s32 writeData(const void*, s32) = 0;
    virtual s32 getLength() const = 0;
    virtual s32 getPosition() const = 0;
    virtual s32 seek(s32, JSUStreamSeekFrom);
    virtual s32 getAvailable() const;
    virtual s32 seekPos(s32, JSUStreamSeekFrom) = 0;
};
