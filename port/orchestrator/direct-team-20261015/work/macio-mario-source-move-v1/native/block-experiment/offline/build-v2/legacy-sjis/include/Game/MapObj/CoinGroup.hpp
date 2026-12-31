#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CoinGroup.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ActorCameraInfo;
class Coin;

class CoinGroup : public LiveActor {
public:
    CoinGroup(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void appear();

    virtual void initCoinArray(const JMapInfoIter&) = 0;
    virtual void placementCoin() {
    }
    virtual const char* getCoinName() const {
        return "\203\122\203\103\203\223(\203\117\203\213\201\133\203\166\224\172\222\165)";
    }

    void killCoinAll();
    void appearCoinAll();
    void appearCoinFix();
    void appearCoinAllTimer();
    void setCoinTrans(s32, const TVec3f&);
    void exeAppear();
    void exeTryStartDemo();
    void exeDemoAppear();
    void exeKill();

    /* 0x8C */ Coin** mCoinArray;
    /* 0x90 */ ActorCameraInfo* mCameraInfo;
    /* 0x94 */ u32 mCoinCount;
    /* 0x98 */ s32 mTimeLimit;
    /* 0x9C */ bool mIsPurpleCoinGroup;
};
