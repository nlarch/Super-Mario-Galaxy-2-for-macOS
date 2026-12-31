#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/SkeletalFishBossRail.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class SkeletalFishBossRail : public LiveActor {
public:
    SkeletalFishBossRail(const char*);

    virtual ~SkeletalFishBossRail();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();

    bool isFillUpPoint(s32) const;
    s32 getFillUpNamePos(s32) const;
    void createFillUpFlag();
    void createFillUpNamePosID();
    void linkFillUpNamePosID();

    s32 _8C;
    bool* mFillUpFlags;  // 0x90
    s32* mNamePosIDs;    // 0x94
    f32 _98;
};