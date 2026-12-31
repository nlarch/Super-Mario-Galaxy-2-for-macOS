#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Gravity/WireGravity.hpp"
#pragma once

#include "Game/Gravity/PlanetGravity.hpp"
#include "Game/Util/Array.hpp"

class WireGravity : public PlanetGravity {
public:
    WireGravity();

    virtual bool calcOwnGravityVector(TVec3f* pDest, f32* pScalar, const TVec3f& rPosition) const;

    void setPointListSize(u32);
    void addPoint(const TVec3f&);

    MR::Vector< MR::AssignableArray< TVec3f > > mPoints;  // 0x28
};
