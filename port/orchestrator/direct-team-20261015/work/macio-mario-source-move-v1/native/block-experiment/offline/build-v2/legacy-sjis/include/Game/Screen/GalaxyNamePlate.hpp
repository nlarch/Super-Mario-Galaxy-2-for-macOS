#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyNamePlate.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyNamePlatePrioritied;

class GalaxyNamePlate : public LayoutActor {
public:
    GalaxyNamePlate(const char*, bool);

    virtual void init(const JMapInfoIter&);
    virtual void kill();
    virtual void control();

    void showUnknown(bool);
    void showNew(bool);
    void showOpen(bool);
    void show(const PetariChar16*, bool);
    void setPos3D(const TVec3f&);
    void setShowBalloonNozzle(bool);
    void show(const PetariChar16*, s32, bool, bool);

    void exeAppearReady();
    void exeAppear();
    void exeWait();

    /* 0x20 */ const char* mGalaxyName;
    /* 0x24 */ bool _24;
    /* 0x25 */ bool _25;
    /* 0x26 */ bool mShowBalloonNozzle;
    /* 0x28 */ GalaxyNamePlatePrioritied* mDrawerEntry;
    /* 0x2C */ s32 _2C;
    /* 0x30 */ bool _30;
};
