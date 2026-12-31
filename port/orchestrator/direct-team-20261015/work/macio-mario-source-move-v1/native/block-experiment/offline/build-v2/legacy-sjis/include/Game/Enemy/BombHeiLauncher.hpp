#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/BombHeiLauncher.hpp"
#pragma once

#include "Game/Enemy/BombHei.hpp"
#include "Game/LiveActor/LiveActor.hpp"

class MapObjConnector;

class BombHeiLauncher : public LiveActor {
public:
    BombHeiLauncher(const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual void initAfterPlacement();
    virtual void control();
    virtual void calcAndSetBaseMtx();

    void startCountdown();
    void onSwitchA();
    void offSwitchA();

    void exeLauncherWait();
    void exeStop();

    TVec3f* getBombVelocity() const {
        return &mBomb->mVelocity;
    }

    /* 0x8C */ BombHei* mBomb;
    /* 0x90 */ s32 mCountdown;
    /* 0x94 */ MapObjConnector* mConnector;
    /* 0x98 */ bool mIsActive;
};
