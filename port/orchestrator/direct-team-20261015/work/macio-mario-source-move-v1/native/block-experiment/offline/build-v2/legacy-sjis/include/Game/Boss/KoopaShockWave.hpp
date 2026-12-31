#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaShockWave.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class Koopa;
class ModelObj;
class PartsModel;

class KoopaShockWave : public LiveActor {
public:
    KoopaShockWave(Koopa*);

    virtual ~KoopaShockWave();
    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void makeActorDead();
    virtual void calcAndSetBaseMtx();
    virtual void updateHitSensor(HitSensor*);
    virtual void attackSensor(HitSensor*, HitSensor*);

    void exeWaveAttack();

private:
    /* 0x08C */ Koopa* mKoopa;
    /* 0x090 */ f32 mAngle;
    /* 0x094 */ TPos3f _94;
    /* 0x0C4 */ TVec3f mUp;
    /* 0x0D0 */ TVec3f mFront;
    /* 0x0DC */ TPos3f mBaseMtx;
    /* 0x10C */ TPos3f mMtx;
    /* 0x13C */ PartsModel* mPartsModel;
    /* 0x140 */ ModelObj* mShadow;
};
