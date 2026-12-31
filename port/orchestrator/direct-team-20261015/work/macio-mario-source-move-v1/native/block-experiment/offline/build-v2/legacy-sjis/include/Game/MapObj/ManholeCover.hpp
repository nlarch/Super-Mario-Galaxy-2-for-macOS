#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ManholeCover.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class ManholeCover : public MapObjActor {
public:
    ManholeCover(const char* pName) : MapObjActor(pName) {
    }

    virtual void init(const JMapInfoIter&);
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void exeWait();
    void exeOpen();
    void exeRattle();
};
