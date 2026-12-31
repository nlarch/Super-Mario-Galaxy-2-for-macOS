#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoCastGroupHolder.hpp"
#pragma once

#include "Game/NameObj/NameObjGroup.hpp"

class DemoCastGroup;
class JMapIdInfo;
class LiveActor;

class DemoCastGroupHolder : public NameObjGroup {
public:
    /// @brief Creates a new `DemoCastGroupHolder`.
    DemoCastGroupHolder();

    bool tryRegisterDemoActor(LiveActor*, const JMapInfoIter&, const JMapIdInfo&) const;
    bool tryRegisterDemoActor(LiveActor*, const char*, const JMapInfoIter&) const;
    DemoCastGroup* getCastGroup(int) const;
    DemoCastGroup* findCastGroup(const char*) const;
};
