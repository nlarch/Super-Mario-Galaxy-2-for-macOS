#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/LiveActor/ShadowDrawer.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class ShadowController;

class ShadowDrawer : public NameObj {
public:
    ShadowDrawer(const char*);

    virtual ~ShadowDrawer() {
    }

    ShadowController* getController() const;
    void setShadowController(ShadowController*);

    /* 0x0C */ ShadowController* mController;
};