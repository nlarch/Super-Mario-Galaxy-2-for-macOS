#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Player/MarioHolder.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class MarioActor;

class MarioHolder : public NameObj {
public:
    MarioHolder();

    virtual ~MarioHolder();

    void setMarioActor(MarioActor* actor);
    MarioActor* getMarioActor() const;

    MarioActor* mActor;
};

namespace MR {
    MarioHolder* getMarioHolder();
};  // namespace MR
