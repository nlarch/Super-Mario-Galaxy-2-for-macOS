#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/BenefitItemLifeUp.hpp"
#pragma once

#include "Game/MapObj/BenefitItemObj.hpp"

class BenefitItemLifeUp : public BenefitItemObj {
public:
    BenefitItemLifeUp(const char*);

    virtual void init(const JMapInfoIter& rIter) {
        BenefitItemObj::init(rIter);
    }
    virtual void initModelAndEfx();
    virtual void exeCatch();
    virtual void runEfx(const char*);
    virtual void stopEfx(const char*);
};
