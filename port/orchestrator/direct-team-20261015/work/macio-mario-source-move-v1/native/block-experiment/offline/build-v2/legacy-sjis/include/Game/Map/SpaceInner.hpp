#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/SpaceInner.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class SpaceInner : public LiveActor {
public:
    /// @brief Creates a new `SpaceInner`.
    /// @param pName A pointer to the null-terminated name of the object.
    SpaceInner(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void calcAnim();
    virtual void appear();

    void exeAppear();
    void exeDisappear();

    void disappear();
    bool isAppeared() const;
};
