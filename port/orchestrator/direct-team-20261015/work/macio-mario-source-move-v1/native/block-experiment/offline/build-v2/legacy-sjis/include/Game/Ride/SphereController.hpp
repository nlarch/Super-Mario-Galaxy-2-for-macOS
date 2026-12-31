#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Ride/SphereController.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>

class SphereController {
public:
    /// @brief Creates a new `SphereController`.
    SphereController();

    virtual f32 calcMoveVector(TVec3f*, const TVec3f&);
    virtual f32 calcJumpPower() const;
    virtual bool doBrake() const;
    virtual void update(const TVec3f&);
    virtual void notifyActivate(){};
    virtual void notifyDeactivate(){};

protected:
    /* 0x04 */ u32 _4;
};
