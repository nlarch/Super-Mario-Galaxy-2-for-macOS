#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/WalkerStateBlowDamage.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/LiveActor.hpp"

class WalkerStateBlowDamageParam {
public:
    int _0;
};

class WalkerStateBlowDamage : public ActorStateBase< LiveActor > {
public:
    WalkerStateBlowDamage(LiveActor* pHost, TVec3f* pDirection, WalkerStateBlowDamageParam* pBlowDamageParam);

    virtual void appear();

    void exeBlow();
    void exeBlowLand();

    /* 0x10 */ TVec3f* mDirection;
    /* 0x14 */ WalkerStateBlowDamageParam* mBlowDamageParam;
};
