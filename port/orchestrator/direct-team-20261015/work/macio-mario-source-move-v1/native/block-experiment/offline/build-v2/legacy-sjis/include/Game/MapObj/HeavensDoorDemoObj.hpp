#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/HeavensDoorDemoObj.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class HeavensDoorDemoObj : public MapObjActor {
public:
    HeavensDoorDemoObj(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual void control();
    virtual void connectToScene(const MapObjActorInitInfo&);

    void exeAppear();
    void exeWait();
    void exeVanish();
    void startInsideCageDemo();

    bool _C4;
};
