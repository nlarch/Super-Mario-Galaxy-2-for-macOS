#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/WPadHolder.cpp"
#include "Game/System/WPadHolder.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/System/WPad.hpp"
#include "Game/System/WPadPointer.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include <revolution/wpad.h>

#define KPAD_STATUS_ARRAY_SIZE 120

WPadReadDataInfo::WPadReadDataInfo() : mStatusArray(), mValidStatusCount() {
    mStatusArray = new KPADStatus[KPAD_STATUS_ARRAY_SIZE];

    MR::zeroMemory(mStatusArray, sizeof(KPADStatus) * KPAD_STATUS_ARRAY_SIZE);
}

KPADStatus* WPadReadDataInfo::getKPadStatus(u32 index) const {
    if (index >= mValidStatusCount) {
        return nullptr;
    }

    return &mStatusArray[index];
}

u32 WPadReadDataInfo::getValidStatusCount() const {
    return mValidStatusCount;
}

WPadHolder::WPadHolder() : mReadDataInfoArray(), mMode(WPAD_SENSOR_BAR_POS_TOP) {
    WPADRegisterAllocator(MR::allocFromWPadHeap, MR::freeFromWPadHeap);
    KPADInit();

    mReadDataInfoArray = new WPadReadDataInfo[WPAD_MAX_CONTROLLERS];

    for (u32 i = 0; i < ARRAY_SIZE(mPad); i++) {
        mPad[i] = new WPad(i);
        mPad[i]->setReadInfo(&mReadDataInfoArray[i]);
    }

    setConnectCallback();
    initSensorBarPosition();
}

void WPadHolder::updateReadDataOnly() {
    WPadReadDataInfo* pReadData;

    for (s32 chan = WPAD_CHAN0; chan < WPAD_MAX_CONTROLLERS; chan++) {
        pReadData = &mReadDataInfoArray[chan];
        pReadData->mValidStatusCount = KPADRead(chan, pReadData->mStatusArray, KPAD_STATUS_ARRAY_SIZE);
        {
            static const char* const eh = std::getenv("PETARI_ENTREES_HOTE");
            static const bool ignorer = eh && std::strcmp(eh, "0") == 0;
            static bool annonce = false;
            static int vues = 0;
            static bool fige[WPAD_MAX_CONTROLLERS] = {};
            static KPADStatus repos[WPAD_MAX_CONTROLLERS];
            if (ignorer && !annonce) { annonce = true; std::fprintf(stderr, "[entrees-hote] run de test : vraies entrees de l'hote ignorees\n"); }
            for (s32 k = 0; k < pReadData->mValidStatusCount && k < KPAD_STATUS_ARRAY_SIZE; k++) {
                KPADStatus* s = &pReadData->mStatusArray[k];
                if (s->hold != 0 && vues < 8) { vues++; std::fprintf(stderr, "[entrees-hote] vraie touche lue chan=%d hold=0x%x %s\n", (int)chan, (unsigned)s->hold, ignorer ? "ignoree" : "gardee"); }
                if (!ignorer) continue;
                if (!fige[chan]) { fige[chan] = true; repos[chan] = *s; }
                const KPADStatus& r = repos[chan];
                s->hold = 0; s->trig = 0; s->release = 0;
                s->acc = r.acc; s->acc_value = r.acc_value; s->acc_speed = r.acc_speed; s->acc_vertical = r.acc_vertical;
                s->dpd_valid_fg = 0;
                if (s->dev_type == WPAD_DEV_CLASSIC) {
                    s->ex_status.cl.hold = 0; s->ex_status.cl.trig = 0; s->ex_status.cl.release = 0;
                    s->ex_status.cl.lstick.x = 0; s->ex_status.cl.lstick.y = 0; s->ex_status.cl.rstick.x = 0; s->ex_status.cl.rstick.y = 0;
                    s->ex_status.cl.ltrigger = 0; s->ex_status.cl.rtrigger = 0;
                } else {
                    s->ex_status.fs.stick.x = 0; s->ex_status.fs.stick.y = 0;
                    if (r.dev_type == s->dev_type) { s->ex_status.fs.acc = r.ex_status.fs.acc; s->ex_status.fs.acc_value = r.ex_status.fs.acc_value; s->ex_status.fs.acc_speed = r.ex_status.fs.acc_speed; }
                }
            }
        }
    }
}

void WPadHolder::updateProjectPadData() {
    for (u32 i = 0; i < ARRAY_SIZE(mPad); i++) {
        mPad[i]->update();
    }
}

void WPadHolder::updateInGame() {
    for (s32 chan = WPAD_CHAN2; chan < WPAD_MAX_CONTROLLERS; chan++) {
        KPADStatus* pStatus = mReadDataInfoArray[chan].getKPadStatus(0);

        if (pStatus == nullptr) {
            continue;
        }

        if (pStatus->wpad_err != WPAD_ERR_NONE) {
            continue;
        }

        WPADDisconnect(chan);
    }
}

void WPadHolder::update() {
    updateReadDataOnly();
    updateProjectPadData();

    switch (mMode) {
    case WPAD_SENSOR_BAR_POS_TOP:
        updateInGame();
        break;
    case WPAD_SENSOR_BAR_POS_BOTTOM:
        break;
    }
}

void WPadHolder::initSensorBarPosition() {
    u8 sensorBarPosition = WPADGetSensorBarPosition();
    f32 level = 0.0f;

    switch (sensorBarPosition) {
    case WPAD_SENSOR_BAR_POS_TOP:
        level = 0.35;
        break;
    case WPAD_SENSOR_BAR_POS_BOTTOM:
        level = -0.15;
        break;
    }

    for (u32 i = 0; i < ARRAY_SIZE(mPad); i++) {
        mPad[i]->mPointer->setSensorBarLevel(level);
    }
}

void WPadHolder::resetPad() {
    KPADReset();

    for (u32 i = 0; i < ARRAY_SIZE(mPad); i++) {
        mPad[i]->resetPad();
    }
}

WPad* WPadHolder::getWPad(s32 channel) {
    u32 channelMax = ARRAY_SIZE(mPad);

    if (channel < channelMax) {
        return mPad[channel];
    }

    return nullptr;
}

void WPadHolder::setConnectCallback() {
    for (s32 chan = WPAD_CHAN0; chan < WPAD_MAX_CONTROLLERS; chan++) {
        WPADSetConnectCallback(chan, WPad::connectCallback);
        WPADSetExtensionCallback(chan, WPad::extensionCallback);
    }
}

namespace {
    WPadHolder* getWPadHolder() NO_INLINE {
        return SingletonHolder< GameSystem >::get()->mObjHolder->mWPadHolder;
    }
};  // namespace

namespace MR {
    WPad* getWPad(s32 channel) {
        return ::getWPadHolder()->getWPad(channel);
    }

    void resetWPad() {
        WPadHolder* pWPadHolder;

        pWPadHolder = ::getWPadHolder();
        pWPadHolder->resetPad();
    }

    void setWPadHolderModeHomeButton() {
        WPadHolder* pWPadHolder;

        pWPadHolder = ::getWPadHolder();
        pWPadHolder->mMode = WPAD_SENSOR_BAR_POS_BOTTOM;
    }

    void setWPadHolderModeGame() {
        WPadHolder* pWPadHolder;

        pWPadHolder = ::getWPadHolder();
        pWPadHolder->mMode = WPAD_SENSOR_BAR_POS_TOP;
    }

    void getHBMKPadData(HBMKPadData* pPadData, s32 chan) {
        u32 type;
        s32 err = WPADProbe(chan, &type);
        KPADStatus* pStatus = ::getWPadHolder()->mReadDataInfoArray[chan].mStatusArray;

        switch (err) {
        case WPAD_ERR_NONE:
        case WPAD_ERR_BUSY:
        case WPAD_ERR_TRANSFER:
            pPadData->kpad = pStatus;
            pPadData->pos = pStatus->pos;
            pPadData->use_devtype = pStatus->dev_type;
            break;
        default:
            pPadData->kpad = nullptr;
            break;
        }
    }

    void setAutoSleepTimeWiiRemote(bool isLongAutoSleep) {
        u8 minute = isLongAutoSleep ? 15 : 5;

        WPADSetAutoSleepTime(minute);
    }
};  // namespace MR
