#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SnowCapsulePlanet.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class SnowCapsulePlanet : public MapObjActor {
public:
    SnowCapsulePlanet(const char*);

    virtual ~SnowCapsulePlanet();
    virtual void init(const JMapInfoIter&);

    void exeCloseWait();
    void exeOpenWait();
    void exeOpen();

    CollisionParts* mDoor1;
    CollisionParts* mDoor2;
};
