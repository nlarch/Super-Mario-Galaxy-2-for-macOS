#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/GameEventFlagChecker.hpp"
#pragma once

#include <revolution/types.h>

class GameDataHolder;
class GameEventFlag;
class GameEventFlagStorage;

class GameEventFlagChecker {
public:
    GameEventFlagChecker(GameDataHolder*);
    bool canOn(const char*) const;
    bool isOn(const char*) const;
    bool tryOn(const char*);
    void reset();
    GameEventFlagStorage* getChunk();
    bool isOnGalaxy(const char*) const;
    bool isOnGalaxyDepended(const char*) const;
    bool isOnComet(const GameEventFlag*) const;

    /* 0x00 */ GameDataHolder* mDataHolder;
    /* 0x04 */ GameEventFlagStorage* mFlagStorage;
};
