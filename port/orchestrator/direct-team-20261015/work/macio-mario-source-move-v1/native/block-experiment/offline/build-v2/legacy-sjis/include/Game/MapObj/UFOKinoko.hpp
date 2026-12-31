#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/UFOKinoko.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class NameObjArchiveListCollector;

class UFOKinoko : public MapObjActor {
public:
    UFOKinoko(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&);
    virtual void initCaseNoUseSwitchB(const MapObjActorInitInfo&);

    static void makeArchiveList(NameObjArchiveListCollector*, const JMapInfoIter&);

    void startMove();

    void exeWait();
    void exeMove();
    void exeStop();
};
