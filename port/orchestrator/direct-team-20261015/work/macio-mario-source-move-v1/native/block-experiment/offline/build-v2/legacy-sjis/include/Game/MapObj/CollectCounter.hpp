#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CollectCounter.hpp"
#pragma once

#include "Game/LiveActor/Nerve.hpp"
#include "Game/Screen/LayoutActor.hpp"
#include <JSystem/JGeometry.hpp>

class CollectCounter : public LayoutActor {
public:
    CollectCounter(const char*);

    virtual ~CollectCounter();
    virtual void init(const JMapInfoIter&);
    virtual void control();

    void exeHide();
    void exeShow();

    void setCount(s32);
    bool tryEndShow();
    void setPosition();

    TVec2f mFollowPosition;  // 0x20
};
