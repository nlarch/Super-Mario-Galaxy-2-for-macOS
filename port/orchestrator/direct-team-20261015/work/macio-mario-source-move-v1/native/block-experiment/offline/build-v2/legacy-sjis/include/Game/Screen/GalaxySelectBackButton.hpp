#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxySelectBackButton.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class ButtonPaneController;

class GalaxySelectBackButton : public LayoutActor {
public:
    /// @brief Creates a new `GalaxySelectBackButton`.
    GalaxySelectBackButton();

    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void control();

    void disappear();
    void decide();
    bool isPointing() const;
    bool tryPointing();
    bool isAppearing() const;
    bool isDisappearing() const;
    void exeAppear();
    void exeDisappear();
    void exeDecide();

private:
    /* 0x20 */ ButtonPaneController* mPaneCtrl;
};
