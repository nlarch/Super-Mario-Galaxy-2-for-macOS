#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JAIAudience.hpp"
#pragma once

#include "JSystem/JGeometry/TVec.hpp"

class JAIAudible;
class JAISoundID;
struct JASSoundParams;

class JAIAudience {
public:
    virtual ~JAIAudience();

    // TODO: Should all be pure virtual.
    virtual JAIAudible* newAudible(const TVec3f&, JAISoundID, const TVec3f*, u32) = 0;
    virtual int getMaxChannels() = 0;
    virtual void deleteAudible(JAIAudible*) = 0;
    virtual u32 calcPriority(JAIAudible*) = 0;
    virtual void mixChannelOut(const JASSoundParams&, JAIAudible*, int) = 0;
};
