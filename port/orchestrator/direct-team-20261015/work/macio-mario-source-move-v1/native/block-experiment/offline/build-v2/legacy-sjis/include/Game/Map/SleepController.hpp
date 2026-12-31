#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/SleepController.hpp"
#pragma once

#include <revolution/types.h>

class JMapInfoIter;
class SwitchEventListener;
class SwitchIdInfo;

class SleepController {
public:
    SleepController(const JMapInfoIter&, SwitchEventListener*);

    void initSync();
    void update();

    /* 0x00 */ SwitchIdInfo* mSwitchIdInfo;
    /* 0x04 */ SwitchEventListener* mSwitchEventListener;
    /* 0x08 */ bool mIsOnSwitchByIdInfo;
};
