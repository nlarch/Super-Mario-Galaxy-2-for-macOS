#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/LavaJamboSunPlanet.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class LodCtrl;
class PartsModel;

class LavaJamboSunPlanet : public LiveActor {
public:
    LavaJamboSunPlanet(const char*);

    virtual ~LavaJamboSunPlanet();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void control();

    void exeWait();
    void exeMove();

    PartsModel* mBloomModel;
    LodCtrl* mLodCtrl;
    f32 _94;
    TVec3f _98;
};
