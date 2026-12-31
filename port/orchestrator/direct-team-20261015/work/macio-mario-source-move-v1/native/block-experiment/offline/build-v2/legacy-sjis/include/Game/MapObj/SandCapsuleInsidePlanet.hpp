#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SandCapsuleInsidePlanet.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class SandCapsuleInsidePlanet : public MapObjActor {
public:
    /// @brief Creates a new `SandCapsuleInsidePlanet`.
    /// @param pName A pointer to the null-terminated name of the object.
    SandCapsuleInsidePlanet(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void initCaseUseSwitchA(const MapObjActorInitInfo&);

    void startOn();
    void startOff();

    void exeWait();
};
