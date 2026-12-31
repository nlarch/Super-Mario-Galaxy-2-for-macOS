#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ClipFieldSwitch.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ClipFieldSwitch : public LiveActor {
public:
    ClipFieldSwitch(const char*);

    virtual ~ClipFieldSwitch();
    virtual void init(const JMapInfoIter&);
    virtual void control();
};