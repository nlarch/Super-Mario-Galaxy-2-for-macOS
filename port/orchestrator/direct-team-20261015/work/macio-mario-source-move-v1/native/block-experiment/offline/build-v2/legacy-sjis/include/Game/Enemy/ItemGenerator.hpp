#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/ItemGenerator.hpp"
#pragma once

#include <revolution/types.h>

class LiveActor;

#define TYPE_NONE 0;
#define TYPE_COIN 1;
#define TYPE_STARPIECE 2;

class ItemGenerator {
public:
    ItemGenerator();

    void setTypeNone();
    void setTypeCoin(s32);
    void setTypeStarPeace(s32);
    void generate(const LiveActor*);
    bool isUseFarSE() const NO_INLINE;

    s32 mNumType;  // 0x00
    u8 mType;      // 0x04
};
