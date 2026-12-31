#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/SunshadeMapHolder.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class SunshadeMapHolder : public NameObj {
public:
    /// @brief Creates a new `SunshadeMapHolder`.
    SunshadeMapHolder();

    /* 0x0C */ TVec3f _C;
};

namespace MR {
    bool isInShadeFromTheSun(const TVec3f&, f32);
    void createSunshadeMapHolder();
};  // namespace MR
