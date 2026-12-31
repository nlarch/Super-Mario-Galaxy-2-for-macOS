#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Camera/CameraParamChunkID.hpp"
#pragma once

#include <revolution/types.h>

class CameraParamChunkID {
public:
    CameraParamChunkID();
    CameraParamChunkID(const CameraParamChunkID&);

    bool operator>(const CameraParamChunkID&) const;
    bool operator==(const CameraParamChunkID&) const;

    virtual char* getBuffer(u32);

    bool equals(s32, const char*) const;
    void createCubeID(s32, u16);
    void createGroupID(s32, const char*, u32, u32);
    void createOtherID(s32, const char*);
    void createEventID(s32, const char*);
    void createStartID(s32, u16);

    /* 0x04 */ s8 mZoneID;
    /* 0x08 */ char* mName;
};

class CameraParamChunkID_Tmp : public CameraParamChunkID {
public:
    inline CameraParamChunkID_Tmp() : CameraParamChunkID() {
    }

    virtual char* getBuffer(u32 size) {
        return &mBuffer[0];
    }

    /* 0x0C */ char mBuffer[0x100];
};
