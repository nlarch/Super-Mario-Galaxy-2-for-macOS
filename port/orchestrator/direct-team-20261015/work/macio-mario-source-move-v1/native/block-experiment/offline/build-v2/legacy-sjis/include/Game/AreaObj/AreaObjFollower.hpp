#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/AreaObjFollower.hpp"
#pragma once

#include "Game/Util/BaseMatrixFollowTargetHolder.hpp"

class AreaObj;

class AreaObjFollower : public BaseMatrixFollower {
public:
    AreaObjFollower(AreaObj*, const JMapInfoIter&);

    virtual void update();

    /* 0x14 */ TPos3f mFollowMtx;
    /* 0x44 */ AreaObj* mObj;
};

namespace MR {
    bool addBaseMatrixFollowerAreaObj(AreaObj*, const JMapInfoIter&);
};  // namespace MR
