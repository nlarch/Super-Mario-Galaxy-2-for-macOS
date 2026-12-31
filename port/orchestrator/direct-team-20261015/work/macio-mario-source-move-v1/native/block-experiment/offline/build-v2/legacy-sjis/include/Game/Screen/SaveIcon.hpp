#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/SaveIcon.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class SaveIcon : public LayoutActor {
public:
    SaveIcon(const LayoutActor* pActor);

    virtual void calcAnim();
    virtual void appear();

private:
    /* 0x20 */ const LayoutActor* mActor;
};
