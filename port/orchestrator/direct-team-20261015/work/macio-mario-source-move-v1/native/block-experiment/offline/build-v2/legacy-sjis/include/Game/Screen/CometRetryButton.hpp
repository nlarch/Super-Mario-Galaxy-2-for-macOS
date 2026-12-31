#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/CometRetryButton.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class ButtonPaneController;
class PlayerMissLeft;

class CometRetryButton : public LayoutActor {
public:
    /// @brief Creates a new `CometRetryButton`.
    /// @param pName The pointer to the null-terminated name of the object.
    CometRetryButton(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void draw() const;
    virtual void appear();
    virtual void kill();
    virtual void control();

    void exeMissLeftWait();
    void exeWait();
    void exeDecided();
    void exeEnd();

private:
    /* 0x20 */ ButtonPaneController* mButtonYesPaneCtrl;
    /* 0x24 */ ButtonPaneController* mButtonNoPaneCtrl;
    /* 0x28 */ PlayerMissLeft* mPlayerMissLeft;
};
