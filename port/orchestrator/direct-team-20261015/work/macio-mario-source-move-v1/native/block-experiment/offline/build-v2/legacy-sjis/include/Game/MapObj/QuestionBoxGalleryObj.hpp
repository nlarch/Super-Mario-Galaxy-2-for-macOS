#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/QuestionBoxGalleryObj.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class QuestionBoxGalleryObj : public MapObjActor {
public:
    QuestionBoxGalleryObj(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void initCaseUseSwitchA(const MapObjActorInitInfo&);
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&);

    void startSwitchOn();
    void startSwitchOff();

    void exeOnWait();
    void exeOnStart();
    void exeOffWait();
    void exeOffStart();
};
