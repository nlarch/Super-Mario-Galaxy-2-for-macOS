#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyMapTitle.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyMapTitle : public LayoutActor {
public:
    /// @brief Creates a new `GalaxyMapTitle`.
    GalaxyMapTitle();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();

    void setModeNormal();
    void setModeHideInformation();
    void startAstroMap();
    void startGalaxyMap();
    void changeToAstroMap();
    void changeToGalaxyMap();
    void exeHide();
    void exeDisplay();
    void exeDisappear();
    void exeAppearToAnother();
    void exeDisappearToAnother() NO_INLINE;
    bool tryDisappear();

private:
    /* 0x20 */ const char* mMessageID;
};
