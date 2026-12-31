#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/WPadStick.cpp"
#include "Game/System/WPadStick.hpp"
#include "Game/System/WPad.hpp"
#include <JSystem/JGeometry/TUtil.hpp>

#define STICK_FLAG_NONE 0x0
#define STICK_FLAG_UP 0x1
#define STICK_FLAG_DOWN 0x2
#define STICK_FLAG_RIGHT 0x4
#define STICK_FLAG_LEFT 0x8

namespace {
    static const f32 sIsOnValue = 0.2f;
}  // namespace

WPadStick::WPadStick(const WPad* pPad)
    : mPad(pPad), mStick(0.0f, 0.0f), mSpeed(), mHold(), mTrigger(), mRelease(), mIsTriggerUp(), mIsTriggerDown(), mIsHoldUp(), mIsHoldDown() {
}

void WPadStick::update() {
    KPADStatus* pStatus = mPad->getKPadStatus(0);

    static const char* const v1Stick = std::getenv("PETARI_V1_STICK");
    float v1X = 0.0f, v1Y = 0.0f;
    if (v1Stick && mPad->mChannel == 0) {
        static unsigned frame = 0;
        ++frame;
        for (const char* p = v1Stick; p && *p;) {
            unsigned at = 0; float x = 0.0f, y = 0.0f;
            if (std::sscanf(p, "%u:%f,%f", &at, &x, &y) != 3) break;
            if (frame >= at) { v1X = x; v1Y = y; }
            p = std::strchr(p, 59);
            if (p) ++p;
        }
    } else if (!MR::isDeviceFreeStyle(pStatus)) {
        return;
    }

    TVec2f stickPrev(mStick);
    if (v1Stick && mPad->mChannel == 0) mStick.set(v1X, v1Y);
    else mStick.set(pStatus->ex_status.fs.stick.x, pStatus->ex_status.fs.stick.y);
    mSpeed = mStick.distance(stickPrev);
    u32 flagPrev = STICK_FLAG_NONE;

    if (stickPrev.x > ::sIsOnValue) {
        flagPrev |= STICK_FLAG_RIGHT;
    }

    if (stickPrev.x < -::sIsOnValue) {
        flagPrev |= STICK_FLAG_LEFT;
    }

    if (stickPrev.y > ::sIsOnValue) {
        flagPrev |= STICK_FLAG_UP;
    }

    if (stickPrev.y < -::sIsOnValue) {
        flagPrev |= STICK_FLAG_DOWN;
    }

    u32 flag = STICK_FLAG_NONE;

    if (mStick.x > ::sIsOnValue) {
        flag |= STICK_FLAG_RIGHT;
    }

    if (mStick.x < -::sIsOnValue) {
        flag |= STICK_FLAG_LEFT;
    }

    if (mStick.y > ::sIsOnValue) {
        flag |= STICK_FLAG_UP;
    }

    if (mStick.y < -::sIsOnValue) {
        flag |= STICK_FLAG_DOWN;
    }

    mHold = flag;
    mTrigger = flag & ~flagPrev;
    mRelease = flagPrev & ~flag;

    if (mStick.y == 0.0f) {
        mIsTriggerUp = false;
        mIsTriggerDown = false;
        mIsHoldUp = false;
        mIsHoldDown = false;
    } else if (mStick.y > 0.0f) {
        if (mIsHoldUp) {
            mIsTriggerUp = false;
        } else {
            mIsTriggerUp = true;
        }

        mIsHoldUp = true;
        mIsHoldDown = false;
    } else {
        if (mIsHoldDown) {
            mIsTriggerDown = false;
        } else {
            mIsTriggerDown = true;
        }

        mIsHoldDown = true;
        mIsHoldUp = false;
    }
}

bool WPadStick::isChanged() const {
    return mSpeed > 0.0001f;
}
