#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/CometEventKeeper.hpp"
#pragma once

#include <revolution.h>

class CometEventExecutorTimeLimit;
class GalaxyCometScreenFilter;
class GalaxyTimeLimitInfo;

class CometEventKeeper {
public:
    /// @brief Creates a new `CometEventKeeper`.
    CometEventKeeper();

    void init();
    bool isStartEvent(const char*) const;
    bool isStartTimeLimitEvent() const;
    void startCometEventIfExist();
    void endCometEvent();
    static u32 getTimeLimitFromTable(const GalaxyTimeLimitInfo*, int);
    void initCometStatus();

private:
    /* 0x0 */ CometEventExecutorTimeLimit* mExecutorTimeLimit;
    /* 0x4 */ GalaxyCometScreenFilter* mScreenFilter;
    /* 0x8 */ const char* mCometName;
    /* 0xC */ s32 mCometStateIndex;
};
