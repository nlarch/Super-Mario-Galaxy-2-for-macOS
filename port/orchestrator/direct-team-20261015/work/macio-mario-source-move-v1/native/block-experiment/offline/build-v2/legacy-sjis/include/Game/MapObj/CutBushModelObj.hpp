#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CutBushModelObj.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class CutBushModelObj : public LiveActor {
public:
    CutBushModelObj(const char*, const char*, bool, MtxPtr);

    virtual ~CutBushModelObj();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void calcAndSetBaseMtx();

    /* 0x8C */ MtxPtr mMtx;
};
