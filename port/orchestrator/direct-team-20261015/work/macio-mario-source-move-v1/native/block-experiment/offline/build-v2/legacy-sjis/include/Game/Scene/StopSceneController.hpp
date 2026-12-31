#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/StopSceneController.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class NameObjGroup;

class StopSceneDelayRequest : public NameObj {
public:
    /// @brief Creates a new `StopSceneDelayRequest`.
    StopSceneDelayRequest();

    virtual void movement();

    /* 0x0C */ s32 mFrame;
    /* 0x10 */ s32 mDelay;
};

class StopSceneController : public NameObj {
public:
    /// @brief Creates a new `StopSceneController`.
    StopSceneController();

    virtual void movement();

    void requestStopScene(s32);
    void requestStopSceneDelay(s32, s32);
    bool isSceneStopped() const;

    /* 0x0C */ NameObjGroup* mDelayRequestArray;
    /* 0x10 */ s32 mFrame;
};
