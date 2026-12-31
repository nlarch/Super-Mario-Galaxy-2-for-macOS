#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaDemoFallToPlanetVs3Lv3.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Koopa;

class KoopaDemoFallToPlanetVs3Lv3 : public ActorStateBase< Koopa > {
public:
    KoopaDemoFallToPlanetVs3Lv3(Koopa* pKoopa);

    virtual ~KoopaDemoFallToPlanetVs3Lv3();
    virtual void init();
    virtual void appear();
    virtual void kill();

    void exeWaitFallDemo();
    void exeFallOutside();
    void exeFallInside();
    void exeLand();
    void exeWaitPlayer();
};
