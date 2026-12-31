#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/WPadStick.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <revolution/types.h>

class WPad;

class WPadStick {
public:
    WPadStick(const WPad*);

    void update();
    bool isChanged() const;

    /* 0x00 */ const WPad* mPad;
    /* 0x04 */ TVec2f mStick;
    /* 0x0C */ f32 mSpeed;
    /* 0x10 */ u32 mHold;
    /* 0x14 */ u32 mTrigger;
    /* 0x18 */ u32 mRelease;
    /* 0x1C */ bool mIsTriggerUp;
    /* 0x1D */ bool mIsTriggerDown;
    /* 0x1E */ bool mIsHoldUp;
    /* 0x1F */ bool mIsHoldDown;
};
