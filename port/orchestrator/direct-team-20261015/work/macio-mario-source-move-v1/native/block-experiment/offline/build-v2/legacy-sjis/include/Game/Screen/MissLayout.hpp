#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MissLayout.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class MissLayout : public LayoutActor {
public:
    /// @brief Creates a new `MissLayout`.
    MissLayout();

    virtual void init(const JMapInfoIter& rIter);
    virtual void kill();

    bool isActive() const;
    void start();
    void exeWait();
    void exeActive();
    void exeEnd();
};
