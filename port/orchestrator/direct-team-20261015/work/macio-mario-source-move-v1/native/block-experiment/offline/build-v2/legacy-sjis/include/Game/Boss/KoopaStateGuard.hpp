#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaStateGuard.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class HitSensor;
class Koopa;

class KoopaStateGuard : public ActorStateBase< Koopa > {
public:
    KoopaStateGuard(Koopa* pKoopa);

    virtual ~KoopaStateGuard();
    virtual void init();

    bool tryStart(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeGuardFace();
    void exeGuardBody();
    void exeGuardTail();
};
