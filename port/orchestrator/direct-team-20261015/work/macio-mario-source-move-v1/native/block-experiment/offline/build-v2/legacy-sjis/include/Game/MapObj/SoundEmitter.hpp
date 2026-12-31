#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SoundEmitter.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class JAISoundID;

class SoundEmitter : public LiveActor {
public:
    SoundEmitter(const char*);

    virtual ~SoundEmitter();
    virtual void init(const JMapInfoIter&);
    virtual void control();

    void exePlaySound();
    void exeStandBy();

    s32 _8C;
};
