#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/YesNoLayout.hpp"
#pragma once

#include "Game/Screen/SimpleLayout.hpp"

class YesNoController;

class YesNoLayout : public SimpleLayout {
public:
    /// @brief Creates a new `YesNoLayout`.
    YesNoLayout();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void kill();
    virtual void control();

    void setInformationMessage(const char*);
    void setSelectMessage(const char*, const char*);
    void exeSelecting();

    /* 0x20 */ YesNoController* mController;
    /* 0x24 */ bool _24;
};
