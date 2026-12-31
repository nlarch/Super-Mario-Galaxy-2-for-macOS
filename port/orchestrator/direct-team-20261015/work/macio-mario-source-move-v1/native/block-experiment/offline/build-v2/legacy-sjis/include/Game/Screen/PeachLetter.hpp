#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/PeachLetter.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class IconAButton;
class NameObjArchiveListCollector;

class PeachLetter : public LayoutActor {
public:
    /// @brief Creates a new `PeachLetter`.
    /// @param pName The pointer to the null-terminated name of the object.
    PeachLetter(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual void movement();
    virtual void appear();

    void exeAppear();
    void exeWait();
    void exeEnd();
    static void makeArchiveList(NameObjArchiveListCollector*, const JMapInfoIter&);

private:
    /// @brief The pointer to the actor instance for the A Button.
    /* 0x20 */ IconAButton* mAButtonIcon;
};
