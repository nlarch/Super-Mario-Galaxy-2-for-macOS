#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Enemy/WalkerStateFunction.hpp"
#pragma once

#include <JSystem/JGeometry.hpp>

class LiveActor;
class WalkerStateParam;

namespace WalkerStateFunction {
    bool isInSightPlayer(const LiveActor* pActor, const TVec3f& rDirection, const WalkerStateParam* pStateParam);

    void calcPassiveMovement(LiveActor* pActor, const WalkerStateParam* pStateParam);
};  // namespace WalkerStateFunction
