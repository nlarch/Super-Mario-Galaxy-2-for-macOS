#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TicoStarRing.hpp"
#pragma once

#include "Game/NPC/Tico.hpp"

class TicoStarRing : public Tico {
public:
    /// @brief Creates a new `TicoStarRing`.
    /// @param pName A pointer to the null-terminated name of the object.
    TicoStarRing(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void kill();

    void initialize(LiveActor*, LiveActor*, const char*);

    void exeWait();

    /* 0x190 */ const char* mGalaxyName;
    /* 0x194 */ LiveActor* _194;
    /* 0x198 */ LiveActor* mTicoGalaxy;
};
