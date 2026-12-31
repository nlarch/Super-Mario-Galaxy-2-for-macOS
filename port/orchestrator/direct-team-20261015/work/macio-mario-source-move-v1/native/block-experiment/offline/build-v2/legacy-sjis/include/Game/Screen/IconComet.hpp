#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/IconComet.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class IconComet : public LayoutActor {
public:
    IconComet();

    virtual void init(const JMapInfoIter&);

    bool appearIfLanding(const char*);
    void appearByCometNameId(int);
    void exeWait();
};