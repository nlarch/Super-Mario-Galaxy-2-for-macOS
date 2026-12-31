#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/RhythmLib/AudRhythmWrap.hpp"
#pragma once

// TODO : these need to be included together in this order to match sinit
// in multiple files. Where should this actually go?
#include "Game/RhythmLib/AudMeTrack.hpp"

#include "Game/RhythmLib/AudMePlayer.hpp"

namespace AudRhythmWrap {
    void rhythmProc();

    inline void newMeTrackMemPool(int n) {
        AudMeTrack::newMemPool(n);
    }
    inline void newMeMemPool(int n) {
        AudMe::newMemPool(n);
    }

};  // namespace AudRhythmWrap
