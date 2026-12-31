#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaDemo.hpp"
#pragma once

#include "Game/Boss/PoltaActionBase.hpp"

class Polta;

class PoltaDemo : public PoltaActionBase {
public:
    PoltaDemo(Polta*);

    virtual ~PoltaDemo();
    virtual void init();
    virtual void control();

    void startDemoSetting();
    void startOpeningDemo();
    void startPowerUpDemo();
    void startDownDemo();
    void startTryDemo(const char*, const Nerve*);

    void exeTryStartDemo();
    void exeOpeningDemo();
    void exePowerUpDemo();
    void exeDownDemo();

    /* 0x14 */ const Nerve* mCurDemoNerve;
    /* 0x18 */ const char* mCurDemoName;
};
