#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoPositionController.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class ActorCameraInfo;

class DemoPositionController : public LiveActor {
public:
    DemoPositionController(const char*, const JMapInfoIter&);

    virtual void control();

    void initAnimCamera(const char*);
    void startDemo(const char*);
    void endDemo(const char*);

    ActorCameraInfo* pCameraInfo;  // 0x8C
};
