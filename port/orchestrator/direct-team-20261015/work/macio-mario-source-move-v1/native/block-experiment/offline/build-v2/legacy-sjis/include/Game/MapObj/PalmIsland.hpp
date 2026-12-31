#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PalmIsland.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class PalmIsland : public LiveActor {
public:
    PalmIsland(const char*);

    virtual ~PalmIsland();
    virtual void init(const JMapInfoIter&);

    void exeFloat();
    void exeWait();

    s32 _8C;     // 0x8C
    TVec3f _90;  // 0x90
    s32 _9C;     // 0x9C
};
