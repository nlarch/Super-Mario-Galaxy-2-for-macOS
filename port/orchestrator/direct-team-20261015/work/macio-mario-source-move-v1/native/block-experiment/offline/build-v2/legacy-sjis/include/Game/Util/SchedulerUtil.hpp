#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/SchedulerUtil.hpp"
#pragma once

namespace MR {
    class ProhibitSchedulerAndInterrupts {
    public:
        ProhibitSchedulerAndInterrupts(bool unused);

        ~ProhibitSchedulerAndInterrupts();

        int mInterruptsStatus;
    };
};  // namespace MR
