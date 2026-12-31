#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/LavaShellTower.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class LavaShellTower : public MapObjActor {
public:
    /// @brief Creates a new `LavaShellTower`.
    /// @param pName A pointer to the null-terminated name of the object.
    LavaShellTower(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&) {};

    void exeWait();
    void exeDemo();
    void exeDone();
};
