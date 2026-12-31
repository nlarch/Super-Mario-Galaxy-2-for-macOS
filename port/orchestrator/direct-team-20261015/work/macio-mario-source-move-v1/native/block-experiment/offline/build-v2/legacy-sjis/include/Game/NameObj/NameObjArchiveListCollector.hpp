#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NameObj/NameObjArchiveListCollector.hpp"
#pragma once

#include <revolution/types.h>

/// @brief Stores archive names of NameObjs.
class NameObjArchiveListCollector {
public:
    /// @brief Creates a new `NameObjArchiveListCollector`.
    NameObjArchiveListCollector();

    void addArchive(const char*);
    const char* getArchive(s32) const;

    s32 getArchiveNum() const {
        return mArchiveNum;
    }

private:
    /* 0x000 */ char mArchive[32][64];
    /* 0x800 */ s32 mArchiveNum;
};
