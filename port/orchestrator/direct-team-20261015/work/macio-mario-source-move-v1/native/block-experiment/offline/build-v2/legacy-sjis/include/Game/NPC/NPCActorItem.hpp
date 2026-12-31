#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/NPCActorItem.hpp"
#pragma once

#include <revolution.h>

class NPCActorItem {
public:
    inline NPCActorItem() {
    }

    // cannot be noinline because of NPCItemParameterReader constructor
    NPCActorItem(const char* pName) {
        mActor = pName;
        mGoods0 = "";
        mGoodsJoint0 = "";
        mGoods1 = "";
        mGoodsJoint1 = "";
    }

    const char* mActor;        // 0x00
    const char* mGoods0;       // 0x4
    const char* mGoodsJoint0;  // 0x08
    const char* mGoods1;       // 0x0C
    const char* mGoodsJoint1;  // 0x10
};
