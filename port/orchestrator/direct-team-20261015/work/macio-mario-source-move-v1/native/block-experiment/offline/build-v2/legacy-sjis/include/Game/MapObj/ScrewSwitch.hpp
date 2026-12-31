#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ScrewSwitch.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class CollisionParts;
class MapObjConnector;

class ScrewSwitch : public LiveActor {
public:
    ScrewSwitch(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void exeWait();
    void exeAdjust();
    void exeScrew();
    void exeEnd();
    void updateBindActorMtx();

    /* 0x8C */ CollisionParts* mCollisionParts;
    /* 0x90 */ LiveActor* _90;
    /* 0x94 */ MapObjConnector* mMapObjConnector;
};
