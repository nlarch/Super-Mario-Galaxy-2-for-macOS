#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/ConfigDataMisc.hpp"
#pragma once

#include "Game/System/BinaryDataChunkHolder.hpp"
#include <revolution/os.h>

class ConfigDataMisc : public BinaryDataChunkBase {
public:
    ConfigDataMisc();

    virtual u32 makeHeaderHashCode() const;
    virtual u32 getSignature() const;
    virtual s32 serialize(u8*, u32) const;
    virtual s32 deserialize(const u8*, u32);
    virtual void initializeData();

    bool isLastLoadedMario() const;
    void setLastLoadedMario(bool);
    void onCompleteEndingMario();
    void onCompleteEndingLuigi();
    bool isOnCompleteEndingMario();
    bool isOnCompleteEndingLuigi();
    OSTime getLastModified() const;
    void updateLastModified();

private:
    /* 0x04 */ u8 mFlag;
    /* 0x08 */ OSTime mLastModified;
};
