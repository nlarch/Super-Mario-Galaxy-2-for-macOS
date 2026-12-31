#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Camera/CameraTargetHolder.hpp"
#pragma once

#include <revolution.h>

class CameraTargetActor;
class CameraTargetObj;
class CameraTargetPlayer;
class LiveActor;
class MarioActor;

class CameraTargetHolder {
public:
    CameraTargetHolder();
    virtual ~CameraTargetHolder() {
    }

    void movement();
    CameraTargetObj* get();
    void set(CameraTargetObj*);
    void set(const LiveActor*);
    void set(const MarioActor*);
    bool isOnGround() const;
    bool isMoving() const;

    /* 0x4 */ CameraTargetObj* mTarget;
    /* 0x8 */ CameraTargetActor* mTargetActor;
    /* 0xC */ CameraTargetPlayer* mTargetPlayer;
};
