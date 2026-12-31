#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/SaveDataBannerCreator.hpp"
#pragma once

#include "Game/System/NerveExecutor.hpp"
#include <revolution/nand.h>

class NANDRequestInfo;
class NANDResultCode;

class SaveDataBannerCreator : public NerveExecutor {
public:
    /// @brief Creates a new `SaveDataBannerCreator`.
    SaveDataBannerCreator();

    void execute();
    bool isDone() const;
    NANDResultCode getResultCode() const;
    void exeNoOperation();
    void exeCreateOnTemporary();
    void exeMoveToHomeDir();
    void setupBannerInfo();

private:
    /* 0x08 */ NANDRequestInfo* mNANDRequestInfo;
    /* 0x0C */ NANDBanner* mBanner;
    /* 0x10 */ char mHomeDir[NAND_MAX_PATH];
};
