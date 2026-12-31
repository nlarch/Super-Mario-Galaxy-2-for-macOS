#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/FirePressureBulletHolder.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class FirePressureBullet;

class FirePressureBulletHolder : public NameObj {
public:
    /// @brief Creates a new `FirePressureBulletHolder`.
    /// @param pName A pointer to the null-terminated name of the object.
    FirePressureBulletHolder(const char* pName);

    virtual ~FirePressureBulletHolder();
    virtual void init(const JMapInfoIter& rIter);

    FirePressureBullet* callEmptyBullet();

    /* 0x0C */ FirePressureBullet* mBullet[8];
};
