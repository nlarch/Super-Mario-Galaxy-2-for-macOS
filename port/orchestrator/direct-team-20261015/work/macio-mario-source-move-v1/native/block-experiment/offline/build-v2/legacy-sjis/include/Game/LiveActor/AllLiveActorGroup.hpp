#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/LiveActor/AllLiveActorGroup.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class AllLiveActorGroup : public LiveActorGroup {
public:
    /// @brief Creates a new `AllLiveActorGroup`.
    AllLiveActorGroup();

    void startInitActorSystemInfo();
    void initActorSystemInfo(const JMapInfoIter&);
    void endInitActorSystemInfo();

    /* 0x18 */ s32 mActorNum;
};

namespace MR {
    AllLiveActorGroup* getAllLiveActorGroup();
    void startInitLiveActorSystemInfo();
    void initLiveActorSystemInfo(const JMapInfoIter&);
    void endInitLiveActorSystemInfo();
};  // namespace MR
