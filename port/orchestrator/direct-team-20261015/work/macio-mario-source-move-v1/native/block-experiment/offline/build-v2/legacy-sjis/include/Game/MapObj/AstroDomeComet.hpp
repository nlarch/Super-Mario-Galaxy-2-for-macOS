#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/AstroDomeComet.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class MiniatureGalaxy;
class PartsModel;

class AstroDomeComet : public LiveActor {
public:
    AstroDomeComet(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void kill();
    virtual void calcAndSetBaseMtx();
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void initSubModel();
    void tryPointing();
    void exeSelect();
    void exeConfirm();

    /* 0x8C */ PartsModel* mBloomModel;
    /* 0x90 */ MiniatureGalaxy* mMiniGalaxy;
    /* 0x94 */ LiveActor** mPointingActors;
};
