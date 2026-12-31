#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/GravityLight.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class LightCylinder;
class MapPartsRailMover;
class MapPartsRotator;

class GravityLight : public LiveActor {
public:
    GravityLight(const char* pName);

    virtual ~GravityLight() {
    }

    virtual void init(const JMapInfoIter& rIter);
    virtual void control();
    virtual MtxPtr getBaseMtx() const {
        return (MtxPtr)&mBaseMtx;
    }

    void exeWait() {
    }

    /* 0x8C */ TMtx34f mBaseMtx;
    /* 0xBC */ LightCylinder* mLightCylinder;
    /* 0xC0 */ MapPartsRailMover* mMapPartsRailMover;
    /* 0xC4 */ MapPartsRotator* mMapPartsRotator;
    /* 0xC8 */ f32 mRadius;
    /* 0xCC */ TVec3f mCenter;
    /* 0xD8 */ bool _D8;
};
