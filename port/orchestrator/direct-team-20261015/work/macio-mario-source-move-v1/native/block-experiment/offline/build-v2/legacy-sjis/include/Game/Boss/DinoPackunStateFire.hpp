#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunStateFire.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class DinoPackun;

class DinoPackunStateFire : public ActorStateBase< DinoPackun > {
public:
    DinoPackunStateFire(DinoPackun*);

    virtual ~DinoPackunStateFire();
    virtual void init();
    virtual void appear();

    void exeNormal();
    void exeFireSign();
    void exeCool();
    void exeFire();
    void requestFire();
    void requestFireDirect();
    void requestFireSign();
    void requestCool();
    void setFire();
    void setFireDirect();
    bool isFire() const NO_INLINE;
    bool isEnableFire() const;
    bool isEnableCool() const;
};
