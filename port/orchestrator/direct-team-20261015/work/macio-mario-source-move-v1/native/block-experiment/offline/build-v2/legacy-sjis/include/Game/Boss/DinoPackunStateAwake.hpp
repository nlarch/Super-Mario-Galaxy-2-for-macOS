#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunStateAwake.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class DinoPackun;

class DinoPackunStateAwake : public ActorStateBase< DinoPackun > {
public:
    DinoPackunStateAwake(DinoPackun*);

    virtual ~DinoPackunStateAwake();
    virtual void appear();
    virtual void kill();

    void exeFind();
};
