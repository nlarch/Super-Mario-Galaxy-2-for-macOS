#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoWipeKeeper.hpp"
#pragma once

#include "Game/Demo/DemoExecutor.hpp"

class DemoWipeInfo {
public:
    /// @brief Creates a new `DemoWipeInfo`.
    DemoWipeInfo();

    /* 0x00 */ const char* mPartName;
    /* 0x04 */ const char* mWipeName;
    /* 0x08 */ s32 mWipeType;
    /* 0x0C */ s32 mWipeFrame;
};

class DemoWipeKeeper : public DemoSheetKeeperBase, public DemoSheetKeeperInfoHolder< DemoWipeInfo > {
public:
    DemoWipeKeeper(DemoExecutor* pExecutor);

    virtual const char* getName() const;

    virtual const char* getTypeString() const;

    virtual void start();
    virtual void update();

    void addInfo(const char* pPartName);

    virtual void executeType(const DemoWipeInfo* pInfo);
};
