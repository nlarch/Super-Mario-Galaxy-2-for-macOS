#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CapsuleCage.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class ActorCameraInfo;

class CapsuleCage : public MapObjActor {
public:
    /// @brief Creates a new `CapsuleCage`.
    /// @param pName A pointer to the null-terminated name of the object.
    CapsuleCage(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual void connectToScene(const MapObjActorInitInfo&);
    virtual void initCaseUseSwitchA(const MapObjActorInitInfo&) {};
    virtual void initCaseNoUseSwitchA(const MapObjActorInitInfo&) {};
    virtual void initCaseUseSwitchB(const MapObjActorInitInfo&);
    virtual void initCaseNoUseSwitchB(const MapObjActorInitInfo&) {};

    void startOpen();

    void exeWait();
    void exeStartCamera();
    void exeOpen();
    void exeEndCamera();

    /* 0xC4 */ ActorCameraInfo* mCameraInfo;
};
