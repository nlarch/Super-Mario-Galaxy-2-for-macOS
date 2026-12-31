#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/RestartCube.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class JMapIdInfo;

class RestartCube : public AreaObj {
public:
    RestartCube(int, const char*);

    virtual ~RestartCube();
    virtual void init(const JMapInfoIter&);

    void updatePlayerRestartIdInfo();
    void changeBgm();

    /* 0x3C */ JMapIdInfo* mIdInfo;
    /* 0x40 */ s32 _40;
    /* 0x44 */ s32 _44;
    /* 0x48 */ bool _48;
};
