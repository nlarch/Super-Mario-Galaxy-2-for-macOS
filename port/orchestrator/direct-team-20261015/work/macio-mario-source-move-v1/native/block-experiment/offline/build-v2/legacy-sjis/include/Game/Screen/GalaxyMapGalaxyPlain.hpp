#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyMapGalaxyPlain.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyNamePlate;

class GalaxyMapGalaxyPlain : public LayoutActor {
public:
    /// @brief Creates a new `GalaxyMapGalaxyPlain`.
    /// @param pHost The pointer to the owning actor instance.
    GalaxyMapGalaxyPlain(const LayoutActor* pHost);

    virtual void init(const JMapInfoIter& rIter);
    virtual void movement();
    virtual void draw() const;
    virtual void calcAnim();
    virtual void appear();
    virtual void kill();
    virtual void control();

    void show(const char*, const char*);
    void adjustTransInScreen();
    void show(const PetariChar16*, const char*);

private:
    /* 0x20 */ const LayoutActor* mHost;
    /* 0x24 */ const char* mPaneName;
    /* 0x28 */ GalaxyNamePlate* mNamePlate;
    /* 0x2C */ PetariChar16* mGalaxyName;
    /* 0x30 */ bool mIsShow;
};
