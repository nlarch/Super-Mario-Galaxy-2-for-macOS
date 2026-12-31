#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaStateGroundRockAttack.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Polta;

class PoltaStateGroundRockAttack : public ActorStateBase< Polta > {
public:
    PoltaStateGroundRockAttack(Polta*);

    virtual ~PoltaStateGroundRockAttack();
    virtual void appear();

    void exeSign();
    void exeGenerate();
    void exeEnd();

    s32 _10;
    bool _14;
};
