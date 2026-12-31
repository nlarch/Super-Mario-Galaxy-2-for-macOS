#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TicoDomeLecture.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class TicoDomeLecture : public LiveActor {
public:
    TicoDomeLecture(const char*);

    virtual ~TicoDomeLecture();
    virtual void init(const JMapInfoIter&);
    virtual void appear();

    void exeWait();
    void exeMove();
    void exeMetamorphosis();

    TVec3f _8C;
    TVec3f _98;
};
