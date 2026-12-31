#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/GameSequenceDirector.hpp"
#pragma once

class GameDataHolder;
class GameDataTemporaryInGalaxy;
class GameSequenceProgress;
class NWC24Messenger;
class SaveDataHandleSequence;

class GameSequenceDirector {
public:
    /// @brief Creates a new `GameSequenceDirector`.
    GameSequenceDirector();

    void initAfterResourceLoaded();
    void update();
    void draw() const;
    bool isInitializedGameDataHolder() const;
    GameDataHolder* getGameDataHolder();
    void executeOnSaveSuccess();
    void executeJustBeforeSave();

    /* 0x00 */ GameDataTemporaryInGalaxy* mGameDataTemporaryInGalaxy;
    /* 0x04 */ GameSequenceProgress* mGameSequenceProgress;
    /* 0x08 */ SaveDataHandleSequence* mSaveDataHandleSequence;
    /* 0x0C */ NWC24Messenger* mNWC24Messenger;
};
