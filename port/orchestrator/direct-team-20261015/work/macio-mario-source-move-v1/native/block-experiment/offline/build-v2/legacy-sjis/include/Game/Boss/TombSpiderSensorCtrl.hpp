#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/TombSpiderSensorCtrl.hpp"
#pragma once

class TombSpider;
class HitSensor;

class TombSpiderSensorCtrl {
public:
    TombSpiderSensorCtrl(TombSpider*);

    void update(HitSensor*);
    bool updateMainParts(HitSensor*);
    bool updateGland(HitSensor*);
    bool updateVitalSpot(HitSensor*);
    bool updateAttackSensor(HitSensor*);
    void initSensor();

    /* 0x00 */ TombSpider* mParent;
};
