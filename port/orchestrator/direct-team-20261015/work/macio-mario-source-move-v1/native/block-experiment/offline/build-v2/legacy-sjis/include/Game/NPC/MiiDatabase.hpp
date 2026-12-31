#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/MiiDatabase.hpp"
#pragma once

#include <revolution/types.h>

struct MiiDatabaseStoreData;

class MiiDatabase {
public:
    ~MiiDatabase();

private:
    /* 0x00 */ u8* _0;
    /* 0x04 */ MiiDatabaseStoreData* mStoreData;
};
