#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/SwitchSynchronizer.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class StageSwitchCtrl;

class SwitchSynchronizer : public NameObj {
public:
    /// @brief Creates a new `SwitchSynchronizer`.
    /// @param pName A pointer to the null-terminated name of the object.
    SwitchSynchronizer(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void movement();

    /* 0x0C */ StageSwitchCtrl* mSwitchCtrl;
    /* 0x10 */ bool mIsCheckSameSwitchState;
};
