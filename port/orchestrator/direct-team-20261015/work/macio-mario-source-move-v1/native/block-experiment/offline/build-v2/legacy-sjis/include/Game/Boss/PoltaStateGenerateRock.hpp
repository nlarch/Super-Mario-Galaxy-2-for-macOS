#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaStateGenerateRock.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Polta;

class PoltaStateGenerateRock : public ActorStateBase< Polta > {
public:
    PoltaStateGenerateRock(Polta*);

    virtual ~PoltaStateGenerateRock();
    virtual void appear();

    void exeSign();
    void exeGenerate();
    void exeEnd();

    /* 0x10 */ s32 mPatternIndex;
    /* 0x14 */ s32 mIndexIntoPattern;
    /* 0x18 */ s32 mMaxIndexIntoPattern;
    /* 0x1C */ s32 mEndDelayStep;
};
