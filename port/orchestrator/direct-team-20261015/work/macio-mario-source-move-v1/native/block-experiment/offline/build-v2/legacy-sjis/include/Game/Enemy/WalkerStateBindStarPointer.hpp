#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/WalkerStateBindStarPointer.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/LiveActor.hpp"

class AnimScaleController;

class WalkerStateBindStarPointer : public ActorStateBase< LiveActor > {
public:
    WalkerStateBindStarPointer(LiveActor* pHost, AnimScaleController* pController);

    virtual void appear();
    virtual void kill();

    bool tryStartPointBind() const;
    void exeBind();

    /* 0x10 */ AnimScaleController* mScaleController;  ///< The controller for scaling the actor during animations.
    /* 0x14 */ s32 mUpdateCounter;                     ///< Counter that is incremented in exeBind. Once it exceeds 5, it updates the actor.
    /* 0x18 */ bool mHasEffect;                        ///< Does the host actor contain the "Touch" effect name?
};
