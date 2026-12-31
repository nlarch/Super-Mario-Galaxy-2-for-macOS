#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/BossStinkBugOpeningDemo.hpp"
#pragma once

#include "Game/Boss/BossStinkBugActionBase.hpp"

class JMapInfoIter;
class DemoPositionController;
class BossStinkBugOpeningDemo : public BossStinkBugActionBase {
public:
    BossStinkBugOpeningDemo(BossStinkBug* pStinkBug, const JMapInfoIter& rIter);

    virtual void appear();

    void exeDemo();
    void exeTryStart();

    /*0x64 */ DemoPositionController* mDemoPositionController;
};
