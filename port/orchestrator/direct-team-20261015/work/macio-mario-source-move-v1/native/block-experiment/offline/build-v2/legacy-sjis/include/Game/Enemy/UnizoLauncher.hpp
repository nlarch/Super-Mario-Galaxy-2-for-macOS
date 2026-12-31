#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/UnizoLauncher.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"

class Unizo;

class UnizoLauncher : public LiveActor {
public:
    UnizoLauncher(const char*);

    virtual ~UnizoLauncher();
    virtual void init(const JMapInfoIter&);

    void exeWait();
    void exeLaunch();

    /* 0x8C */ Unizo** mUnizos;
    /* 0x90 */ s32 mUnizoNum;
};
