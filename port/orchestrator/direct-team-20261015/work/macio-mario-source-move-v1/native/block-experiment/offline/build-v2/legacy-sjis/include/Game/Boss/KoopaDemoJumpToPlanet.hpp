#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaDemoJumpToPlanet.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Koopa;

class KoopaDemoJumpToPlanet : public ActorStateBase< Koopa > {
public:
    KoopaDemoJumpToPlanet(Koopa* pKoopa);

    virtual ~KoopaDemoJumpToPlanet();
    virtual void init();
    virtual void kill();

    void startReady();

    void exeStart();
    void exeFall();
    void exeLand();
    void exeWaitPlayer();
};
