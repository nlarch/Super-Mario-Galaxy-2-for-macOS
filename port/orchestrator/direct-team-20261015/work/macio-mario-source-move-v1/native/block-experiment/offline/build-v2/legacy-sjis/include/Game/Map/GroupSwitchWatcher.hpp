#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/GroupSwitchWatcher.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class StageSwitchCtrl;

class GroupSwitchWatcher : public LiveActor {
public:
    GroupSwitchWatcher(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void control();

    /* 0x8C */ StageSwitchCtrl* mSwitchCtrl;
    /* 0x90 */ s32 mNumSwitches;
    /* 0x94 */ s32 mLogicType;
    /* 0x98 */ s32 mActionType;
};
