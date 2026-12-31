#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JAISoundStarter.hpp"
#pragma once

#include "JSystem/JAudio2/JAISound.hpp"
#include "JSystem/JAudio2/JASGlobal.hpp"
#include "JSystem/JGeometry/TVec.hpp"

struct JAISoundStarter : public JASGlobalInstance< JAISoundStarter > {
    JAISoundStarter(bool setInstance);

    virtual ~JAISoundStarter();
    virtual bool startSound(JAISoundID id, JAISoundHandle* handlePtr, const TVec3f* posPtr) = 0;
    bool startLevelSound(JAISoundID id, JAISoundHandle* handlePtr, const TVec3f* posPtr);
};
