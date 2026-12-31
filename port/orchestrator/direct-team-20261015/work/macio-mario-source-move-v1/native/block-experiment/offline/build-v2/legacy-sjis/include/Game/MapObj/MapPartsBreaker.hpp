#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/MapPartsBreaker.hpp"
#pragma once

#include "Game/MapObj/MapPartsFunction.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class MapPartsBreaker : MapPartsFunction {
public:
    void exeWait();
    void exeReactToTornado();
    void exeBreak();

    u32 _18;
    TVec3f _1C;
    TVec3f _28;
    f32 _34;
    u8 _38;
};
