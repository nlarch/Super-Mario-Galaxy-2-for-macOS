#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/BigFanHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class BigFan;

class BigFanHolder : public DeriveActorGroup< BigFan > {
public:
    BigFanHolder();

    void calcWindInfo(TVec3f*, const TVec3f&, f32*);
};

class BigFanFunction {
public:
    static void createBigFanHolder();
    static void calcWindInfo(TVec3f*, const TVec3f&, f32*);
    static void registerBigFan(BigFan*);
};
