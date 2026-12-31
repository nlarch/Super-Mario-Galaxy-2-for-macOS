#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaSensorCtrl.hpp"
#pragma once

class HitSensor;
class Koopa;

class KoopaSensorCtrl {
public:
    /// @brief Creates a new `KoopaSensorCtrl`.
    /// @param pHost The pointer to the owning Bowser actor instance.
    KoopaSensorCtrl(Koopa* pHost);

    void update(HitSensor* pSensor);
    void initSensor();

private:
    /// @brief The pointer to the owning Bowser actor instance.
    /* 0x0 */ Koopa* mHost;
};
