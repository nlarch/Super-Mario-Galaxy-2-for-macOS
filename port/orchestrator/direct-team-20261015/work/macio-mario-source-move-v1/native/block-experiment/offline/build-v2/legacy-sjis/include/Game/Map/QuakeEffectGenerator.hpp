#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/QuakeEffectGenerator.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class QuakeEffectGenerator : public LiveActor {
public:
    /// @brief Creates a new `QuakeEffectGenerator`.
    QuakeEffectGenerator();

    virtual void init(const JMapInfoIter&);

    void exeWait();
    void exeWaitInArea();
    void exeQuaking();
};
