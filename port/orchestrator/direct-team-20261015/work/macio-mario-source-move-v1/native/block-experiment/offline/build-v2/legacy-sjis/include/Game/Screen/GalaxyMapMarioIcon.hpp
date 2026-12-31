#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyMapMarioIcon.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyMapMarioIcon : public LayoutActor {
public:
    GalaxyMapMarioIcon(LayoutActor*, const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual void control();

    void showBlink();

private:
    /* 0x20 */ LayoutActor* _20;
    /* 0x24 */ const char* _24;
};
