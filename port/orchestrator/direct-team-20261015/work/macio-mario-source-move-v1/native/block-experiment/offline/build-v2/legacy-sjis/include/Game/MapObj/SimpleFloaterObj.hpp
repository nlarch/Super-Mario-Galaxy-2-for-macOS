#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SimpleFloaterObj.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/MapObj/MapPartsFloatingForce.hpp"

class SimpleFloaterObj : public LiveActor {
public:
    SimpleFloaterObj(const char*);

    virtual ~SimpleFloaterObj();
    virtual void init(const JMapInfoIter&);

    void exeWait();
    inline bool isVelocityClose() {
        return _90->_50.length() < 0.3f;
    }

    const char* _8C;
    MapPartsFloatingForce* _90;
    TVec3f _94;
};
