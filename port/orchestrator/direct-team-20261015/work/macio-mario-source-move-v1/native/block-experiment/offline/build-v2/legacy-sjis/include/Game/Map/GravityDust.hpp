#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/GravityDust.hpp"
#pragma once

#include "Game/Effect/MultiEmitterParticleCallBack.hpp"

class LiveActor;

class GravityDustParticleCallBack : public MultiEmitterParticleCallBack {
public:
    GravityDustParticleCallBack(const LiveActor* pActor);

    virtual ~GravityDustParticleCallBack();

    virtual void execute(JPABaseEmitter* pEmitter, JPABaseParticle* pParticle);

    /* 0x04 */ const LiveActor* mActor;
};
