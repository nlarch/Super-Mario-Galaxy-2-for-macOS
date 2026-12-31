#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/Sun.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class Sun : public LiveActor {
public:
    /// @brief Creates a new `Sun`.
    /// @param pName A pointer to the null-terminated name of the object.
    Sun(const char* pName);

    virtual ~Sun();
    virtual void init(const JMapInfoIter& rIter);
};
