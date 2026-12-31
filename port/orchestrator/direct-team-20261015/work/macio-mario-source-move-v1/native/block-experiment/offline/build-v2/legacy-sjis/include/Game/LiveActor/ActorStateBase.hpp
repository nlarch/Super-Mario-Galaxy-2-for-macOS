#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/LiveActor/ActorStateBase.hpp"
#pragma once

#include "Game/System/NerveExecutor.hpp"

class ActorStateBaseInterface : public NerveExecutor {
public:
    ActorStateBaseInterface(const char* pName) : NerveExecutor(pName) {
    }

    virtual void init() {
    }

    virtual void appear() {
        mIsDead = false;
    }

    virtual void kill() {
        mIsDead = true;
    }

    virtual bool update();

    virtual void control() {
    }

    /* 0x8 */ bool mIsDead;
};

template < typename T >
class ActorStateBase : public ActorStateBaseInterface {
public:
    ActorStateBase(const char* pName, T* pHost) : ActorStateBaseInterface(pName), mHost(pHost) {
    }

    T* getHost() const {
        return mHost;
    }

    /* 0xC */ T* mHost;
};
