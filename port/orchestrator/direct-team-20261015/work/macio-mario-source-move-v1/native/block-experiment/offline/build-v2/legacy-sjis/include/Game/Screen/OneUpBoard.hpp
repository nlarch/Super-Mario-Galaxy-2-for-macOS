#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/OneUpBoard.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class OneUpBoard : public LayoutActor {
public:
    OneUpBoard();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void control();

    void popup(s32 oneUpNum);
    void calcPos();
    void exeWait();
    void exeAppear();
};
