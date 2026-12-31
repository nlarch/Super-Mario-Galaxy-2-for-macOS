#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/PoltaStateStagger.hpp"
#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"

class Polta;
class HitSensor;

class PoltaStateStagger : public ActorStateBase< Polta > {
public:
    PoltaStateStagger(Polta*);

    virtual ~PoltaStateStagger();
    virtual void appear();

    void exeWait();

    bool isEnableSensor() const;
    void setActionName(const char*);

    u8 padding[0xC];
    /* 0x1C */ const char* mActionName;
    bool _20;
};
