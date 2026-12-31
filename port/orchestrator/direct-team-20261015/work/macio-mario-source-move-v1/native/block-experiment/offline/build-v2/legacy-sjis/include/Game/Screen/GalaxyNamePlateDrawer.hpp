#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxyNamePlateDrawer.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"
#include "Game/Util/Array.hpp"

class LayoutActor;

struct GalaxyNamePlatePrioritied {
    /* 0x0 */ const LayoutActor* mHostActor;
    /* 0x4 */ u32 mZ;

    GalaxyNamePlatePrioritied(const LayoutActor* pActor) : mHostActor(pActor), mZ() {
    }
};

class GalaxyNamePlateDrawer : public NameObj {
public:
    /// @brief Creates a new `GalaxyNamePlateDrawer`.
    GalaxyNamePlateDrawer();

    virtual void init(const JMapInfoIter& rIter);
    virtual void draw() const;

    GalaxyNamePlatePrioritied* registerPlate(const LayoutActor*);

private:
    /* 0xC */ MR::Vector< MR::FixedArray< GalaxyNamePlatePrioritied*, 16 > > mPlateArray;
};

namespace MR {
    GalaxyNamePlatePrioritied* registerToGalaxyNamePlateDrawer(const LayoutActor*);
};  // namespace MR
