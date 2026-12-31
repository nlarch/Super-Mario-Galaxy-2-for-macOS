#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/SignBoard.hpp"
#pragma once

#include "Game/NPC/NPCActor.hpp"

class FollowCollisionArea;

class SignBoard : public NPCActor {
public:
    /// @brief Creates a new `SignBoard`.
    /// @param pName A pointer to the null-terminated name of the object.
    SignBoard(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void control();
    virtual void attackSensor(HitSensor*, HitSensor*);

    void exeWait();

    /* 0x15C */ u32 _15C;
};
