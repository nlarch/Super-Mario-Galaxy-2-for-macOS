#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderVitalSpot.hpp"
#pragma once

#include "Game/LiveActor/PartsModel.hpp"

class TombSpiderVitalSpot : public PartsModel {
public:
    TombSpiderVitalSpot(LiveActor*, const char*, const TVec3f&, const TVec3f&, const char*);

    virtual void init(const JMapInfoIter& rIter);

    void startChance();
    void endChance();
    void startDamage();
    void recover();
    bool isDamage() const;

    void exeWait();
    void exeChanceWait();
    void exeDamageStart();
    void exeDamageWait();
    void exeRecover();
};
