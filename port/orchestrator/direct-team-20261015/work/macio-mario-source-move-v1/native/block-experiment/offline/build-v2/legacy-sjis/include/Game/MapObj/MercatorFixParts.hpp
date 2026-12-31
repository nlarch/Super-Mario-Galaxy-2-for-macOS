#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/MercatorFixParts.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MapPartsAppearController;

class MercatorFixParts : public LiveActor {
public:
    MercatorFixParts(const char*);

    virtual ~MercatorFixParts();
    virtual void init(const JMapInfoIter&);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    /* 0x8C */ MapPartsAppearController* mAppearController;
};
