#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyCometScreenFilter.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyCometScreenFilter : public LayoutActor {
public:
    /// @brief Creates a new `GalaxyCometScreenFilter`.
    GalaxyCometScreenFilter();

    void setCometType(const char*);

    /* 0x20 */ bool _20;
};
