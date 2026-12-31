#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/DirectDrawUtil.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <revolution/gx.h>

namespace MR {
    void ddSetVtxFormat(u32);
    void ddChangeTev();
    void ddSendVtxData(const TVec3f&, const TVec3f&, const TVec2f&);
    void ddSendVtxData(const TVec3f&, const TVec2f&);
    void ddLightingOn(u16);
    void ddLightingOff();
};  // namespace MR
