#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/BloomArea.hpp"
#pragma once

#include "Game/AreaObj/ImageEffectArea.hpp"

class BloomArea : public ImageEffectArea {
public:
    BloomArea(int, const char*);

    virtual ~BloomArea();
    virtual void init(const JMapInfoIter&);

    virtual const char* getManagerName() const {
        return "ImageEffectArea";
    }

    /* 0x40 */ u8 mThreshold;
    /* 0x41 */ u8 mIntensity;
    /* 0x44 */ s32 mIntensity1;
    /* 0x48 */ s32 mIntensity2;
};
