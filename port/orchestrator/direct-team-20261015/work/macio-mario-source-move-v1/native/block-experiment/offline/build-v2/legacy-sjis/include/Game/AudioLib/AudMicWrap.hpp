#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudMicWrap.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>

namespace AudMicWrap {
    void setMicMtx(MtxPtr, s32);
    void setMicEnv();
    const TVec3f& getMicPos();
};  // namespace AudMicWrap
