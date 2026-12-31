#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/ScreenPreserver.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class ScreenPreserver : public NameObj {
public:
    /// @brief Creates a new `ScreenPreserver`.
    ScreenPreserver();

    virtual void draw() const;

    void captureIfAllow();
    void activate();
    void deactivate();

    /* 0x0C */ bool mIsActive;
    /* 0x0D */ u8 _D[3];
};
