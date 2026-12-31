#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MovieStarter.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MovieStarter : public LiveActor {
public:
    /// @brief Creates a new `MovieStarter`.
    /// @param pName A pointer to the null-terminated name of the object.
    MovieStarter(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void kill();
    virtual void control();

private:
    /* 0x8C */ s32 mMovieType;
};
