#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/KillerGunnerSingle.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class KillerGunnerSingle : public LiveActor {
public:
    KillerGunnerSingle(const char*);

    virtual ~KillerGunnerSingle();
    virtual void init(const JMapInfoIter&);
    virtual void attackSensor(HitSensor*, HitSensor*);

    void exeWait();
    void exeCharge();
    void exeAttack();
    void exeShoot();
};
