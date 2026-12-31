#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/ChangeBgmCube.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class ChangeBgmCube : public AreaObj {
public:
    ChangeBgmCube(int, const char*);

    virtual ~ChangeBgmCube();
    virtual void init(const JMapInfoIter&);
    virtual void movement();

    /* 0x3C */ u8 _3C;
};
