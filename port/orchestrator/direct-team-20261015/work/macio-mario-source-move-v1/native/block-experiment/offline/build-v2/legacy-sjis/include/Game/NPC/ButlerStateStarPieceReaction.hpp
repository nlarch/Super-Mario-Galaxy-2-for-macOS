#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/ButlerStateStarPieceReaction.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include <revolution/types.h>

class TalkMessageCtrl;

class ButlerStateStarPieceReaction : public ActorStateBase< LiveActor > {
public:
    ButlerStateStarPieceReaction(LiveActor*, const JMapInfoIter&, const char*);

    virtual void init();
    virtual void appear();

    void exeWait();

    /* 0x10 */ TalkMessageCtrl* mTalkMessage;
    /* 0x14 */ bool _14;
};
