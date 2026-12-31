#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudBgmKeeper.hpp"
#pragma once

#include "Game/AudioLib/AudBgm.hpp"

class AudBgmKeeper {
public:
    enum BgmType {
        BgmType_Single = 0,
        BgmType_Multi = 1,
    };

    /// @brief Creates a new `AudBgmKeeper`.
    AudBgmKeeper();

    ~AudBgmKeeper() {};

    AudBgm* get(BgmType);
    void release(AudBgm*);
    AudSingleBgm* getValidSingleBgm();
    AudMultiBgm* getValidMultiBgm();

    /* 0x000 */ AudSingleBgm mSingleBgm[2];
    /* 0x3B8 */ AudMultiBgm mMultiBgm[2];
    /* 0x7B8 */ u8 mSingleBgmActiveFlags;
    /* 0x7B9 */ u8 mMultiBgmActiveFlags;
};
