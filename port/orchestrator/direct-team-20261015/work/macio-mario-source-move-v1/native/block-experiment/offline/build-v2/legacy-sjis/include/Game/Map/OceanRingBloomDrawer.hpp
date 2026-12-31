#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/OceanRingBloomDrawer.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class OceanRing;

class OceanRingBloomDrawer : public NameObj {
public:
    OceanRingBloomDrawer(OceanRing*);

    virtual ~OceanRingBloomDrawer();
    virtual void init(const JMapInfoIter&);
    virtual void draw() const;

    OceanRing* mRing;  // 0xC
};