#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ShockWaveGenerator.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ActorCameraInfo;

class ShockWaveGenerator : public LiveActor {
public:
    ShockWaveGenerator(const char*);

    virtual void init(const JMapInfoIter& rIter);
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void exeWait();
    void exeDemoEcho();
    void exeGenerate();

    void startShockWave();
    void sendMsgShockWaveToNearEnemy();
    bool isHitCylinder(HitSensor* pSender, HitSensor* pReceiver) const;

    bool isPlayerInCameraStartRange() const;

    /* 0x8C */ ActorCameraInfo* mCameraInfo;
};
