#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Effect/ParticleEmitterHolder.hpp"
#pragma once

#include "Game/Effect/ParticleEmitter.hpp"
#include "Game/Util/Array.hpp"

class EffectSystem;

class ParticleEmitterHolder {
public:
    ParticleEmitterHolder(const EffectSystem*, int);

    void update(bool);
    void forceDeleteAllOneTimeEmitters();
    void forceDeleteAllEmitters();
    void requestMovementOnAllEmitters();
    ParticleEmitter* findAvailableParticleEmitter();
    void requestMovementOffAllLoopEmitters();

    /* 0x0 */ const EffectSystem* mEffectSystem;
    /* 0x4 */ MR::AssignableArray< ParticleEmitter > mEmitters;
};
