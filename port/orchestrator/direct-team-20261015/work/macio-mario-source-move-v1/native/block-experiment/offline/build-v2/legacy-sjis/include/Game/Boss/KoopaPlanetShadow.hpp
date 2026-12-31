#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaPlanetShadow.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class Koopa;

class KoopaPlanetShadow : public LiveActor {
public:
    KoopaPlanetShadow(const Koopa* pKoopa);

    virtual ~KoopaPlanetShadow();
    virtual void init(const JMapInfoIter& rIter);
    virtual void calcAndSetBaseMtx();

    /* 0x8C */ const Koopa* mKoopa;
    /* 0x90 */ MtxPtr mHipMtx;
};
