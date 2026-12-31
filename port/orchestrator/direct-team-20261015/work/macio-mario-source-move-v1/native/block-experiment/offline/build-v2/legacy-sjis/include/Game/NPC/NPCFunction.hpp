#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/NPCFunction.hpp"
#pragma once

#include <revolution/types.h>

class NPCActorItem;

namespace NPCFunction {
    void createNPCData();
    void deleteNPCData();
    bool getNPCItemData(NPCActorItem*, s32);
};  // namespace NPCFunction
