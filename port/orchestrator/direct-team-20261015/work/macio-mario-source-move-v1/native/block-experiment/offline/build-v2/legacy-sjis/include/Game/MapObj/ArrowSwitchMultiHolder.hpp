#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ArrowSwitchMultiHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class ArrowSwitchMulti;
class ArrowSwitchTarget;
class JMapIdInfo;

class ArrowSwitchMultiHolder : public DeriveActorGroup< ArrowSwitchMulti > {
public:
    /// @brief Creates a new `ArrowSwitchMultiHolder`.
    ArrowSwitchMultiHolder();

    ArrowSwitchMulti* findSwitch(const JMapIdInfo*);
};

namespace MR {
    void createArrowSwitchMultiHolder();
    void registerArrowSwitchMulti(ArrowSwitchMulti*);
    void registerArrowSwitchTarget(ArrowSwitchTarget*);
};  // namespace MR
