#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoCastSubGroup.hpp"
#pragma once

#include "Game/Demo/DemoCastGroup.hpp"
#include "Game/Demo/DemoExecutor.hpp"

class DemoCastSubGroup : public DemoCastGroup {
public:
    DemoCastSubGroup(const char*);

    virtual ~DemoCastSubGroup();
    virtual void init(const JMapInfoIter&);
    virtual bool tryRegisterDemoActor(LiveActor*, const JMapInfoIter&, const JMapIdInfo&);

    DemoExecutor* mExecutor;  // 0x14
};
