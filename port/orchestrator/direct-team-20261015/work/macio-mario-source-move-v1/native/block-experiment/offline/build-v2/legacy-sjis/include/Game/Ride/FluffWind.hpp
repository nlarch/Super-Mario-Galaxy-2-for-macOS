#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Ride/FluffWind.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class FluffWindEffect : public LiveActor {
public:
    FluffWindEffect(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void makeActorDead();
    virtual void startClipped();

    void initEffectInfo(const TVec3f&, const TVec3f&, const TVec3f&, const char*, f32);

    void exeBrowWind();

    /* 0x8C */ const char* mEffectName;
    /* 0x90 */ TPos3f mMtx;
    /* 0xC0 */ s32 mTimer;
};

class FluffWind : public LiveActor {
public:
    FluffWind(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void makeActorDead();

    /* 0x8C */ s32 mNumEffects;
    /* 0x90 */ FluffWindEffect** mEffects;
};

class FluffWindHolder : public LiveActorGroup {
public:
    FluffWindHolder();

    void calcWindInfo(const TVec3f& rPosition, TVec3f* pWindDirection, f32* pWindStrength) const;
};

namespace FluffFunction {
    bool calcFluffWindInfo(const TVec3f& rPosition, TVec3f* pWindDirection, f32* pWindStrength);
};  // namespace FluffFunction
