#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CoinBox.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class CoinBox : public LiveActor {
public:
    CoinBox(const char*);

    virtual ~CoinBox();
    virtual void init(const JMapInfoIter&);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void exeWait();
    void exeHit();
};
