#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/StageFileLoader.hpp"
#pragma once

#include <revolution/types.h>

class StageFileLoader {
public:
    StageFileLoader(const char*);

    void startLoadingStageFile();
    void waitLoadedStageFile();
    void makeStageArchiveNameList();
    static void makeStageArchiveName(char*, u32, const char*);
    void mountFilesInStageMapFile(const char*);

    char* mStageFiles[0x18];  // 0x0
    s32 mZoneCount;           // 0x60
};