#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/LightUtil.hpp"
#pragma once

#include "Game/Util/Color.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class DrawBuffer;
class LiveActor;

namespace MR {
    void loadLight(s32);
    void loadLightPlayer();
    void initActorLightInfoLightType(LiveActor*, s32);
    void initActorLightInfoDrawBuffer(LiveActor*, DrawBuffer*);
    void requestPointLight(const LiveActor*, TVec3f, Color8, f32, s32);
};  // namespace MR
