#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/BenefitItemInvincible.hpp"
#pragma once

#include "Game/MapObj/BenefitItemObj.hpp"

class BenefitItemInvincible : public BenefitItemObj {
public:
    BenefitItemInvincible(const char*);

    virtual ~BenefitItemInvincible();
    virtual void init(const JMapInfoIter&);
    virtual void appearThrowUp();
    virtual void initModelAndEfx();
    virtual void exeCatch();
    virtual void runBck(const char*);
    virtual void runEfx(const char*);
    virtual void stopEfx(const char*);
    virtual void initEscape();
    virtual void doEscape();

    /* 0x13C */ TVec3f mUpAxis;
    /* 0x148 */ TVec3f mFwdAxis;
};
