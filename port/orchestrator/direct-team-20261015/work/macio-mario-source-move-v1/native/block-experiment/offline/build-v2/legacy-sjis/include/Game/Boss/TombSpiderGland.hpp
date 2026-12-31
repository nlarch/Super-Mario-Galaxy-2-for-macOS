#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderGland.hpp"
#pragma once

#include "Game/LiveActor/PartsModel.hpp"

class TombSpiderGland : public PartsModel {
public:
    TombSpiderGland(LiveActor*, const char*, const TVec3f&, const TVec3f&, const char*);

    virtual void init(const JMapInfoIter& rIter);

    void startActive();
    void startDamage();
    bool isActive() const;
    bool isDamage() const;

    void exeWait();
    void exeActiveWait();
    void exeDamageStart();
    void exeDamageWait();
};
