#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaDemoFallToPlanetVs3Lv2.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Koopa;

class KoopaDemoFallToPlanetVs3Lv2 : public ActorStateBase< Koopa > {
public:
    KoopaDemoFallToPlanetVs3Lv2(Koopa* pKoopa);

    virtual ~KoopaDemoFallToPlanetVs3Lv2();
    virtual void init();
    virtual void appear();
    virtual void kill();

    void exeWaitFall();
    void exeDemoFall();
    void exeFallToLand();
    void exeLand();
    void exeWaitPlayer();
};
