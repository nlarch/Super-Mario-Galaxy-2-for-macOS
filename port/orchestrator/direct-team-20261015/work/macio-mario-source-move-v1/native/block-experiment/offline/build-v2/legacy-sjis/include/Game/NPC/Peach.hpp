#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/Peach.hpp"
#pragma once

#include "Game/NPC/NPCActor.hpp"

class Peach : public NPCActor {
public:
    Peach(const char*);

    virtual ~Peach();
    virtual void init(const JMapInfoIter&);

    void exeWait();
};
