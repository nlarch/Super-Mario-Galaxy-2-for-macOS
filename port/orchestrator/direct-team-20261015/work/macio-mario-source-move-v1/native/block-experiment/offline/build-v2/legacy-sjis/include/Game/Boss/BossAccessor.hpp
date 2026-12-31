#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossAccessor.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class Koopa;
class LiveActor;

class BossAccessor : public NameObj {
public:
    /// @brief Creates a new `BossAccessor`
    BossAccessor();

    LiveActor* getBoss() const {
        return mBoss;
    }

    void setBoss(LiveActor* pBoss) {
        mBoss = pBoss;
    }

private:
    /* 0x00 */ LiveActor* mBoss;
};

namespace BossAccess {
    Koopa* getBossAccessorKoopa();
    void setBossAccessorKoopa(Koopa* pKoopa);
};  // namespace BossAccess
