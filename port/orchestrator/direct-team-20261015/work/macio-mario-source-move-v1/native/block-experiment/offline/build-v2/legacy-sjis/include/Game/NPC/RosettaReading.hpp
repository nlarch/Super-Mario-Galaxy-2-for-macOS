#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/RosettaReading.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"

class NameObjArchiveListCollector;
class PictureBookLayout;

class RosettaReading : public LiveActor {
public:
    /// @brief Creates a new `RosettaReading`.
    /// @param pName A pointer to the null-terminated name of the object.
    RosettaReading(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void kill();

    static void makeArchiveList(NameObjArchiveListCollector* pCollector, const JMapInfoIter& rIter);

    void exePictureBookBefore();
    void exePictureBook();
    void exePictureBookAfter();

private:
    /* 0x8C */ PictureBookLayout* mPictureBookLayout;
};
