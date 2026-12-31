#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/PenguinStudent.hpp"
#pragma once

#include "Game/NPC/NPCActor.hpp"

class RemovableTurtle;

class PenguinStudent : public NPCActor {
public:
    PenguinStudent(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void attackSensor(HitSensor*, HitSensor*);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    bool branchFunc(u32);
    bool tryReleaseTurtle();
    void exeSwim();
    void exeLead();
    void exeSlow();

    s32 _15C;
    RemovableTurtle* mRemovableTurtle;  //_160
    LiveActor* mActor;                  //_164
    f32 _168;
};
