#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JAudio2/JASCallback.hpp"
#pragma once

#include <revolution/types.h>

typedef s32 JASCallback(void*);

#define JASCALLBACK_MAX_CALLBACKS 32

struct JASCallbackMgr {
    struct TCallback {
        TCallback() : mCallback(nullptr), mArg(nullptr) {
        }

        /* 0x0 */ JASCallback* mCallback;
        /* 0x4 */ void* mArg;
    };

    bool regist(JASCallback*, void*);
    s32 reject(JASCallback*, void*);
    void callback();

    /* 0x0 */ TCallback mCallbacks[JASCALLBACK_MAX_CALLBACKS];
};
