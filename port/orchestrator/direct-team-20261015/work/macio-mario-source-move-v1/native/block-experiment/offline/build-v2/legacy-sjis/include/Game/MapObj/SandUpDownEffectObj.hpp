#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/SandUpDownEffectObj.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class TriangleFilterFunc;

class SandUpDownEffectObj : public LiveActor {
public:
    /// @brief Creates a new `SandUpDownEffectObj`.
    /// @param pName A pointer to the null-terminated name of the object.
    SandUpDownEffectObj(const char* pName);

    virtual void init(const JMapInfoIter& rIter);

    void startMoveUp();
    void startMoveDown();
    bool checkSandHit();
    bool isUfoTop() const;

    void exeWait();
    void exeFallingRock();
    void exeFallingRockAndSmoke();
    void exeBurySmokePrepare();
    void exeBurySmoke();
    void exeBuryEnd();

private:
    /* 0x8C */ f32 _8C;
    /* 0x90 */ f32 _90;
    /* 0x94 */ TVec3f _94;
    /* 0xA0 */ TPos3f _A0;
    /* 0xD0 */ TriangleFilterFunc* _D0;
};
