#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossStinkBugFinishDemo.hpp"
#pragma once

#include "Game/Boss/BossStinkBugActionBase.hpp"

class DemoPositionController;
class JMapInfoIter;

class BossStinkBugFinishDemo : public BossStinkBugActionBase {
public:
    BossStinkBugFinishDemo(BossStinkBug* pHost, const JMapInfoIter& rIter);

    virtual void appear();

    void exeDemo();
    void exeTryStart();
    void exeAppearPowerStar();

    /* 0x64 */ DemoPositionController* mDemoPositionController;
};
