#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/SystemWipeHolder.hpp"
#pragma once

#include "Game/Screen/WipeHolderBase.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class SystemWipeHolder : public WipeHolderBase {
public:
    /// @brief Creates a new `SystemWipeHolder`.
    SystemWipeHolder();

    /// @brief Intializes the `SystemWipeHolder` while being placed into a scene.
    /// @param rIter The reference to an iterator over a `JMapInfo`.
    virtual void init(const JMapInfoIter& rIter);

    virtual void movement();

    /// @brief Draws the `SystemWipeHolder` to the screen.
    virtual void draw() const;

    virtual void calcAnim();
    virtual void updateWipe(const char*);

    void setWipeRingCenter(const TVec3f&);
    void startGameScreenCapture();
    void drawGameScreenCapture() const;

    bool isCurrentAlive() const;

private:
    /* 0x1C */ bool _1C;
};

namespace MR {
    SystemWipeHolder* createSystemWipeHolder();
};  // namespace MR
