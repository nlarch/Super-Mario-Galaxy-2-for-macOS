#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CannonFortressBreakStep.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class MapObjActorInitInfo;

class CannonFortressBreakStep : public MapObjActor {
public:
    /// @brief Creates a new `CannonFortressBreakStep`.
    /// @param pName A pointer to the null-terminated name of the object.
    CannonFortressBreakStep(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&);
    virtual void initCaseNoUseSwitchB(const MapObjActorInitInfo&);

    void exeWait();
    void exeFall();
    void exeFallStart();
    void exeBreak();
    void startFall();
};
