#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PeachCastleGardenPlanet.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class PartsModel;

class PeachCastleGardenPlanet : public MapObjActor {
public:
    PeachCastleGardenPlanet(const char*);

    virtual ~PeachCastleGardenPlanet();
    virtual void init(const JMapInfoIter&);
    virtual void connectToScene(const MapObjActorInitInfo&);
    virtual void initCaseUseSwitchA(const MapObjActorInitInfo&);

    void startDamage();
    void exeWait();
    void exeDamage();

    PartsModel* _C4;
};
