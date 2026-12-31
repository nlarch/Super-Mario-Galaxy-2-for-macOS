#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/SurfingGuidance.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class SurfingGuidance : public LayoutActor {
public:
    SurfingGuidance();

    virtual void init(const JMapInfoIter&);

    void activate();
    void levelOffReady();
    void levelOffHold();
    void levelOffSuccess();
    void turnLeftReady();
    void turnLeftHold();
    void turnLeftSuccess();
    void turnRightReady();
    void turnRightHold();
    void turnRightSuccess();
    void deactivate();
    void exeFadeIn();
    void exeLevelOffReady();
    void exeLevelOffHold();
    void exeLevelOffSuccess();
    void exeTurnLeftReady();
    void exeTurnLeftHold();
    void exeTurnLeftSuccess();
    void exeTurnRightReady();
    void exeTurnRightHold();
    void exeTurnRightSuccess();
    void exeFadeOut();

private:
    /* 0x20 */ u32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ u32 _28;
    /* 0x2C */ u8 _2C;
};
