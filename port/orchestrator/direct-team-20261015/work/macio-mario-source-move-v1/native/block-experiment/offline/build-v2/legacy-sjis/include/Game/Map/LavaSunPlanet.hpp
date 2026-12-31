#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/LavaSunPlanet.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class LodCtrl;
class MapPartsRotator;

class LavaSunPlanet : public LiveActor {
public:
    /// @brief Creates a new `LavaSunPlanet`.
    /// @param pName A pointer to the null-terminated name of the object.
    LavaSunPlanet(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void calcAndSetBaseMtx();

    /* 0x8C */ MapPartsRotator* mRotator;
    /* 0x90 */ const char* mObjName;
    /* 0x94 */ LodCtrl* mLodCtrl;
};
