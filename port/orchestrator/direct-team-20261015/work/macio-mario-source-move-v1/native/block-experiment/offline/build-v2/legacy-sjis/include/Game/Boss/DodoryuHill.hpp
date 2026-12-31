#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DodoryuHill.hpp"
#pragma once

#include "Game/Enemy/MogucchiHill.hpp"

class Dodoryu;

class DodoryuHill : public MogucchiHill {
public:
    DodoryuHill(Dodoryu* pHost);

    virtual bool notifyAppearAttackToPlayer(HitSensor*, HitSensor*);

    /* 0xF8 */ Dodoryu* mHost;
};
