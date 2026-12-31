#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaStateJumpAway.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Koopa;

class KoopaStateJumpAway : public ActorStateBase< Koopa > {
public:
    KoopaStateJumpAway(Koopa* pKoopa);

    virtual ~KoopaStateJumpAway();
    virtual void init();
    virtual void appear();

    void exeJumpStart();
    void exeJump();
    void exeLand();
};
