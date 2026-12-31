#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/LavaHomeSeesaw.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "JSystem/JGeometry/TVec.hpp"

class LavaHomeSeesawRotator;
class ProjmapEffectMtxSetter;

class LavaHomeSeesaw : public LiveActor {
public:
    LavaHomeSeesaw(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void control();
    virtual void calcAndSetBaseMtx();

    /* 0x8C */ LavaHomeSeesawRotator* mSeesawRotator;
    /* 0x90 */ ProjmapEffectMtxSetter* mMtxSetter;
    /* 0x94 */ TVec3f _94;
    /* 0xA0 */ f32 mYOffset;
};
