#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoCtrlBase.hpp"
#pragma once

#include <revolution/types.h>

class ActorCameraInfo;
class JMapInfoIter;
class LiveActor;

class DemoCtrlBase {
public:
    DemoCtrlBase(LiveActor*, const char*);

    void init(const JMapInfoIter&);
    void end();
    void update();
    bool isDone() const;
    bool isExistEndFrame() const;
    bool tryStart();

    LiveActor* mActor;             // 0x0
    ActorCameraInfo* mCameraInfo;  // 0x04
    const char* mDemoName;         // 0x08
    s32 mCurrentFrame;             // 0x0C
    bool _10;
};
