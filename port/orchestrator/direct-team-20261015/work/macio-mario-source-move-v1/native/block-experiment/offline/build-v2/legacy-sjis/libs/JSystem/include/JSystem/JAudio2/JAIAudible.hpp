#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JAIAudible.hpp"
#pragma once

#include "JSystem/JGeometry/TVec.hpp"

struct JASSoundParams;

class JAIAudible {
public:
    virtual ~JAIAudible();
    virtual JASSoundParams* getOuterParams(int) = 0;
    virtual void calc() = 0;

    TVec3f& getPos() {
        return mPos;
    }
    void setPos(const TVec3f& other) {
        mPos.set(other);
    }

    /* 0x04 */ TVec3f mPos;
};
