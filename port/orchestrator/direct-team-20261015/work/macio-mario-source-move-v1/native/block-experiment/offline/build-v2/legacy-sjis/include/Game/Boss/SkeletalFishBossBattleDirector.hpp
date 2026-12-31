#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/SkeletalFishBossBattleDirector.hpp"
#pragma once

#include "Game/LiveActor/ModelObj.hpp"

class SkeletalFishBoss;
class SubmarineVolcanoBigColumn;

class SkeletalFishBossBattleDirector : public NameObj {
public:
    SkeletalFishBossBattleDirector(SkeletalFishBoss*);

    virtual ~SkeletalFishBossBattleDirector();
    virtual void movement();

    void initiate();
    void startPowerUpDemo1();
    void startPowerUpDemo2();
    void playGuardAnim(const char*, s32);
    void tryColumnCollision(HitSensor*);
    void pauseOffCast();
    void endPowerUpDemo1();
    void endPowerUpDemo2();
    void killGuard();
    void appearBirdLouse();
    void killBirdLouse();

    SkeletalFishBoss* mFishBoss;                // 0xC
    SubmarineVolcanoBigColumn* mColumns[0x20];  // 0x10
    s32 _90;
    LiveActor* _94[0x10];
    s32 _D4;
    ModelObj* mGuardModels[4];  // 0xD8
};