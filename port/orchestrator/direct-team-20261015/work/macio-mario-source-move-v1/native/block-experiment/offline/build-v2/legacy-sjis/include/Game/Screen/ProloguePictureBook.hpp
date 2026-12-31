#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/ProloguePictureBook.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class IconAButton;

class ProloguePictureBook : public LayoutActor {
public:
    ProloguePictureBook();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void kill();
    virtual void control();

    void exeActive();
    void exePlaying();
    void exeKeyWait();
    void exeEnd();
    bool isEnd() const;

private:
    /* 0x20 */ IconAButton* mIconAButton;
    /* 0x24 */ u32 mPage;
};
