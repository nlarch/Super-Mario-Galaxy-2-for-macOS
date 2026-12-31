#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoCastGroup.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class JMapIdInfo;
class LiveActor;
class LiveActorGroup;

class DemoCastGroup : public NameObj {
public:
    DemoCastGroup(const char*);

    virtual ~DemoCastGroup() {
    }

    virtual void init(const JMapInfoIter&);
    virtual bool tryRegisterDemoActor(LiveActor*, const JMapInfoIter&, const JMapIdInfo&);
    virtual bool tryRegisterDemoActor(LiveActor*, const char*, const JMapInfoIter&);
    virtual void registerDemoActor(LiveActor*, const JMapInfoIter&);

    JMapIdInfo* mInfo;       // 0xC
    LiveActorGroup* mGroup;  // 0x10
};
