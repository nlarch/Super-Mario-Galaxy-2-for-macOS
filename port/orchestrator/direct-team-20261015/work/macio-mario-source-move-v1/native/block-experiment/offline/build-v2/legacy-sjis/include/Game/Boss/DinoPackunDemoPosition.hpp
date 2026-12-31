#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunDemoPosition.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class DinoPackunDemoPosition : public LiveActor {
public:
    /// @brief Creates a new `DinoPackunDemoPosition`.
    /// @param pName A pointer to the null-terminated name of the object.
    DinoPackunDemoPosition(const char* pName);

    virtual ~DinoPackunDemoPosition();
    virtual void init(const JMapInfoIter&);
    virtual void control();

    void startOpeningDemo();
    void endDemo();
    void exeOpeningDemo();
};
