#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyConfirmLayout.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class BackButton;
class ButtonPaneController;

class GalaxyConfirmLayout : public LayoutActor {
public:
    /// @brief Creates a new `GalaxyConfirmLayout`.
    GalaxyConfirmLayout();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void control();

    bool isSelected() const;
    bool isSelectedYes() const;
    void requestMovementOn();
    void exeSelecting();
    void exeSelectedBackButton();
    void exeSelected();

private:
    /* 0x20 */ ButtonPaneController* mPaneCtrl;
    /* 0x24 */ BackButton* mBackButton;
};
