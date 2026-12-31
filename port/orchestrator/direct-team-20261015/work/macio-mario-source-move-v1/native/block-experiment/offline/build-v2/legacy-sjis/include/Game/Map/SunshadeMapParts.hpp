#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/SunshadeMapParts.hpp"
#pragma once

#include "Game/MapObj/GeneralMapParts.hpp"

class SunshadeMapParts : public GeneralMapParts {
public:
    SunshadeMapParts(const char*);

    virtual ~SunshadeMapParts();
    virtual void init(const JMapInfoIter&);
    virtual void calcAnim();

    CollisionParts* mCollision;  // 0xE8
};

namespace MR {
    NameObj* createSunshadeMapParts(const char*);
};  // namespace MR
