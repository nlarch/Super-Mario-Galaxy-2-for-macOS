#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunFire.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"

class DinoPackunFire;

class DinoPackunFireHolder : public DeriveActorGroup< DinoPackunFire > {
public:
    DinoPackunFireHolder(s32);
};

class DinoPackunFire : public LiveActor {
public:
    DinoPackunFire(const char*);

    virtual ~DinoPackunFire();
    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver);

    void appearShot(const TVec3f&, const TVec3f&);
    void exeShot();
    void exeGround();

    TQuat4f _8C;
};
