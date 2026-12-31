#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/GameEventValueChecker.hpp"
#pragma once

#include "Game/System/BinaryDataChunkHolder.hpp"

struct GameEventValue {
    /* 0x00 */ const char* mName;
    /* 0x04 */ u16 mDefaultValue;
};

class GameEventValueChecker : public BinaryDataChunkBase {
public:
    GameEventValueChecker();

    virtual u32 makeHeaderHashCode() const;
    virtual u32 getSignature() const;
    virtual s32 serialize(u8*, u32) const;
    virtual s32 deserialize(const u8*, u32);
    virtual void initializeData();

    u32 getValue(const char*) const;
    void setValue(const char*, u16);

    s32 findIndex(const char*) const;
    s32 findIndexFromHashCode(u16) const;

    /* 0x04 */ u16* mValues;
    /* 0x08 */ s32 mNumValues;
};
