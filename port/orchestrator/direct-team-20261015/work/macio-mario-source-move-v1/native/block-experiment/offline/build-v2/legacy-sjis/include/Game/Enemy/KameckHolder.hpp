#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/KameckHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class Kameck;

class KameckHolder : public DeriveActorGroup< Kameck > {
public:
    KameckHolder(s32);

    void startDemoAppear();
    void endDemoAppear();
    void deadForceAll();
};
