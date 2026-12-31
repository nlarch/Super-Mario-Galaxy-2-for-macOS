#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Gravity/GraviryFollower.hpp"
#pragma once

#include "Game/Util/BaseMatrixFollowTargetHolder.hpp"

class GlobalGravityObj;
class PlanetGravity;

class GraviryFollower : public BaseMatrixFollower {
public:
    GraviryFollower(GlobalGravityObj* pGravityObj, const JMapInfoIter& rIter);

    virtual void setGravityFollowHost(const NameObj* pHost);
    virtual void update();

    /* 0x14 */ PlanetGravity* mGravity;
};

namespace MR {
    bool addBaseMatrixFollowerGravity(GlobalGravityObj* pGravityObj, const JMapInfoIter& rIter);
};  // namespace MR
