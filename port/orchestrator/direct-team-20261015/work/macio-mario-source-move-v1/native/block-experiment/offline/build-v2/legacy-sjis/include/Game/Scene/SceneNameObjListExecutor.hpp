#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/SceneNameObjListExecutor.hpp"
#pragma once

#include "Game/NameObj/NameObjListExecutor.hpp"

class SceneNameObjListExecutor : public NameObjListExecutor {
public:
    SceneNameObjListExecutor() : NameObjListExecutor() {
    }

    virtual void initMovementList();
    virtual void initCalcAnimList();
    virtual void initCalcViewAndEntryList();
    virtual void initDrawList();
};
