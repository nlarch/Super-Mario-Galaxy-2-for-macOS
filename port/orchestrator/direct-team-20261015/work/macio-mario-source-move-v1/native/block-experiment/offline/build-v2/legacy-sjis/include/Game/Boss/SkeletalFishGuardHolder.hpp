#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/SkeletalFishGuardHolder.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class SkeletalFishBoss;
class SkeletalFishGuard;
class SkeletalFishBossRail;

class SkeletalFishGuardHolder : public NameObj {
public:
    SkeletalFishGuardHolder(SkeletalFishBoss*, s32, const char*);

    virtual ~SkeletalFishGuardHolder();
    virtual void movement();

    void forceAppearAll();
    void forceKillAll();
    void killAll();
    void notifyAttack(SkeletalFishGuard*);
    void invalidate();
    void validate();
    void checkRailChangedAndReset();
    s32 countAppearableGuard() const;
    s32 countGuardAlive() const;
    void checkDistanceAndAppear(s32);
    void appearGuard(s32, s32);
    void createAndInitGuard();

    SkeletalFishBoss* mFishBoss;      // 0xC
    SkeletalFishBossRail* mBossRail;  // 0x10
    s32 mNumGuards;                   // 0x14
    SkeletalFishGuard** mGuards;      // 0x18
    f32 _1C;
    u8 _20;
};