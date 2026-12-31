#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/PostureHolder.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>

class LiveActor;

class PostureHolder {
public:
    PostureHolder(const LiveActor* pActor);

    void store(const LiveActor* pActor);
    void restore(LiveActor* pActor);

private:
    /* 0x00 */ TVec3f mScale;
    /* 0x0C */ TVec3f mRotation;
    /* 0x18 */ TVec3f mPosition;
};
